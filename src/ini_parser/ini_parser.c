#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ini_parser.h"
#include "dynamic_queue.h"

#define LINE_SIZE 1024

struct key{
    char* name;
    char* value;
};

struct section{
    char* name;
    struct key **keys;
    int key_count;
};

struct IniDocument{
    struct section** sections;
    int section_count;
};

char *aux_trim_inplace(char *str)
{
    if(!str) return str;

    char *start = str;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }

    if (*start == '\0') {
        str[0] = '\0';
        return str;
    }

    char *end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end)) {
        end--;
    }
    *(end + 1) = '\0';

    if (start != str) {
        memmove(str, start, (size_t)((end + 1) - start) + 1);
    }

    return str;
}

static int string_digit_count(const char* string, const char digit)
{
    if(!string) return 0;
    int count = 0;
    for(int i = 0; i<strlen(string); i++){
        if(string[i] == digit){
            count++;
        }
    }
    return count;
}

static char* dup_string(const char* src)
{
    if(!src) return NULL;
    int len = strlen(src);
    char* copy = (char*)malloc(len+1);
    if(!copy) return NULL;
    memcpy(copy, src, len+1);
    return copy;
}

static int aux_close_section(struct section* sec, queue key_queue)
{
    if(sec->key_count == 0){
        sec->keys = NULL;
    } else {
        sec->keys = (struct key**)malloc(sizeof(struct key*)*sec->key_count);
        if(!sec->keys){
            return 0;
        } 
    }

    int i = 0;
    while(!queueIsEmpty(key_queue)){
        sec->keys[i] = (struct key*)dequeue(key_queue);
        i++;
    }
    return 1;
}

IniStatus ini_parser_file(const char* filepath, IniDocument **out_doc)
{
    if(!filepath || !out_doc){
        return INI_ERR_ARG;
    }
    *out_doc = NULL;

    FILE* arqv_ini = fopen(filepath, "r");
    if(!arqv_ini){
        return INI_ERR_IO;
    }

    IniStatus status = ini_parser_stream(arqv_ini, out_doc);

    fclose(arqv_ini);
    return status;
}
IniStatus ini_parser_stream(FILE* stream, IniDocument **out_doc)
{
    if(!stream || !out_doc) return INI_ERR_ARG;
    *out_doc = NULL;
    //inicia todas as variaveis
    IniStatus status = INI_OK;
    IniDocument *doc = NULL;
    struct key *key = NULL;
    struct section *section = NULL;
    queue sec_queue = NULL;
    queue key_queue = NULL;

    doc = calloc(1, sizeof(*doc));
    if(!doc){
        status = INI_ERR_NOMEM;
        goto cleanup;
    }

    sec_queue = createQueue();
    key_queue = createQueue();
    if(!sec_queue || !key_queue){
        status = INI_ERR_NOMEM;
        goto cleanup;
    }

    section = (struct section*)malloc(sizeof(struct section));
    if(section == NULL){
        status =  INI_ERR_NOMEM;
        goto cleanup;
    }
    
    section->key_count = 0;
    section->keys = NULL;
    section->name = dup_string("default");
    if(!section->name){
        status = INI_ERR_NOMEM;
        goto cleanup;
    }

    int line_count = 0;
    char line[LINE_SIZE];
    char section_name[256];

    while(fgets(line, LINE_SIZE, stream) != NULL){
        line_count++;
        int line_len = strlen(line);

        int line_enter = (line_len > 0 && line[line_len-1] == '\n');
        
        //vê se a linha não estourou o buffer, se estourou ignora e passa para a proxima linha
        if(!line_enter && !feof(stream)){ 
            char ch;
            while((ch = fgetc(stream)) != EOF && ch != '\n'){}
            continue;
        }

        line[strcspn(line, "\r\n")] = '\0';
        aux_trim_inplace(line); //limpa a linha

        line_len = strlen(line);
        if(line_len == 0) continue; //ignora linha vazia
    
        if(!line || line[0] == ';' || line[0] == '#') continue; //ignora comentarios

        if((line[0] == '[' && line[line_len-1] != ']') || (line[line_len-1] == ']' && line[0] != '[')){
            status = INI_ERR_SYNTAX;
            goto cleanup;
        }
        if(string_digit_count(line, '[') > 1 || string_digit_count(line, ']') >1){
            status = INI_ERR_SYNTAX;
            goto cleanup;
        }

        //verifica se esta começando uma nova seção
        if(line[0] == '[' && line[line_len-1] == ']'){
            if(line_len == 2){
                status = INI_ERR_SYNTAX;
                goto cleanup;
            }

            if(aux_close_section(section, key_queue) == 0){
                status = INI_ERR_NOMEM;
                goto cleanup;
            }
            doc->section_count++;
            enqueue(sec_queue, section);
            section = NULL;
            
            section_name[0] = '\0';
            if(sscanf(line, "[%255[^]]]", section_name) != 1){
                status = INI_ERR_SYNTAX;
                goto cleanup;
            }
            aux_trim_inplace(section_name);

            if(section_name[0] == '\0'){
                status = INI_ERR_SYNTAX;
                goto cleanup;
            }

            section = (struct section*)malloc(sizeof(struct section));
            if(section == NULL){
                status = INI_ERR_NOMEM;
                goto cleanup;
            } 

            section->key_count = 0;
            section->keys = NULL;
            section->name = dup_string(section_name);
            if(!section->name){
                status = INI_ERR_NOMEM;
                goto cleanup;
            }

            continue;
        }

        char *eq = strchr(line, '=');
        if(!eq){
            status = INI_ERR_SYNTAX;
            goto cleanup;
        }

        *eq = '\0';

        char *key_name = aux_trim_inplace(line);
        char *key_value = aux_trim_inplace(eq+1);

        if(key_name[0] == '\0' || key_value[0] == '\0'){
            status = INI_ERR_SYNTAX;
            goto cleanup;
        }

        key = (struct key*)malloc(sizeof(struct key));
        if(key == NULL){
            status = INI_ERR_NOMEM;
            goto cleanup;
        } 

        section->key_count++;
        key->name = dup_string(key_name);
        key->value = dup_string(key_value);
        if(!key->value || !key->name){
            status = INI_ERR_NOMEM;
            goto cleanup;
        }
        enqueue(key_queue, key);
        key = NULL;
          
    }
    if(ferror(stream)){
        status = INI_ERR_IO;
        goto cleanup;
    }
    
    if(aux_close_section(section, key_queue) == 0){
        status = INI_ERR_NOMEM;
        goto cleanup;
    }
    doc->section_count++;
    enqueue(sec_queue, section);
    section = NULL;

    doc->sections = (struct section**)malloc(sizeof(struct section*)*doc->section_count);
    if(doc->sections == NULL){
        status = INI_ERR_NOMEM;
        goto cleanup;
    }

    int i = 0;
    while(!queueIsEmpty(sec_queue)){
        doc->sections[i] = (struct section*)dequeue(sec_queue);
        i++;
    }

    *out_doc = doc;
    doc = NULL;

    cleanup:
        if(key){
            free(key->name);
            free(key->value);
            free(key);
        }
        if(section){
            free(section->name);
            free(section->keys);
            free(section);
        }
        if(key_queue){
            while(!queueIsEmpty(key_queue)){
                struct key* k = (struct key*)dequeue(key_queue);
                if(k){
                    if(k->name){
                        free(k->name);
                    }
                    if(k->value){
                        free(k->value);
                    }
                    free(k);
                }
            }
            killQueue(key_queue);
        }
        if(sec_queue){
            while(!queueIsEmpty(sec_queue)){
                struct section* s = (struct section*)dequeue(sec_queue);
                if(s){
                    free(s->name);
                    if(s->keys){
                        for(int i = 0; i < s->key_count; i++){
                            if(s->keys[i]){
                                free(s->keys[i]->name);
                                free(s->keys[i]->value);
                                free(s->keys[i]);
                            }  
                        }
                        free(s->keys);
                    }
                    free(s);
                }
            }
            killQueue(sec_queue);
        }
        if(doc){
            ini_free(doc);
        }


    return status;
}

/* busca por seções */
int ini_section_count(const IniDocument *doc)
{
    if(!doc) return 0;
    return doc->section_count;
}
char* ini_section_name(const IniDocument *doc, const int sec_index)
{
    if(!doc || sec_index < 0 || sec_index >= doc->section_count) return NULL;
    return doc->sections[sec_index]->name;
}

/* busca por chaves em seções */
int ini_key_count(const IniDocument *doc, const char* section)
{
    if(!doc || !section) return 0;
    for(int i = 0; i<doc->section_count; i++){
        if(strcmp(doc->sections[i]->name, section) == 0){
            return doc->sections[i]->key_count;
        }
    }
    return 0;
}
int ini_key_count_at(const IniDocument *doc, const int section)
{
    if(!doc || section < 0 || section >= doc->section_count) return 0;
    return doc->sections[section]->key_count;
}
char* ini_key_name_at(const IniDocument *doc, const int section, const int key)
{
    if(!doc || section < 0 || section >= doc->section_count) return NULL;
    if(key < 0 || key >= doc->sections[section]->key_count) return NULL;
    return doc->sections[section]->keys[key]->name;
}
char* ini_key_name(const IniDocument *doc, const char* section, const int key_index)
{
    if(!doc || !section || key_index < 0) return NULL;

    for(int i = 0; i<doc->section_count; i++){
        if(strcmp(doc->sections[i]->name, section) == 0){
            if(key_index >= doc->sections[i]->key_count) return NULL;
            return doc->sections[i]->keys[key_index]->name;
        }
    }
    return NULL;
}

/* busca por valores a partir de uma seção e uma chave */
char* ini_get_value(const IniDocument *doc, const char* section, const char* key)
{
    if(!doc || !section || !key) return NULL;

    for(int i = 0; i < doc->section_count; i++){
        if(strcmp(doc->sections[i]->name, section) == 0){
            for(int j = 0; j < doc->sections[i]->key_count; j++){
                if(strcmp(doc->sections[i]->keys[j]->name, key) == 0){
                    return doc->sections[i]->keys[j]->value;
                }
            }
            return NULL;
        }
    }
    return NULL;
}
char* ini_get_value_at(const IniDocument *doc, const int section, const int key){
    if(!doc || section < 0 || section >= doc->section_count || key < 0 || key >= doc->sections[section]->key_count){
        return NULL;
    }

    return doc->sections[section]->keys[key]->value;
}

/* libera memória utilizada para salvar os dados lidos */
void ini_free(IniDocument *doc)
{
    if(!doc) return;

    for(int i = 0; i < doc->section_count; i++){
        if(!doc->sections[i]) continue;
        for(int j = 0; j < doc->sections[i]->key_count; j++){
            if(!doc->sections[i]->keys[j]) continue;
            if(doc->sections[i]->keys[j]->name){
                free(doc->sections[i]->keys[j]->name);
            }
            if(doc->sections[i]->keys[j]->value){
                free(doc->sections[i]->keys[j]->value);
            }
            free(doc->sections[i]->keys[j]);
        }
        if(doc->sections[i]->name){
            free(doc->sections[i]->name);
        }
        if(doc->sections[i]->keys){
            free(doc->sections[i]->keys);
        }
        free(doc->sections[i]);
    }
    free(doc->sections);
    free(doc);
}
