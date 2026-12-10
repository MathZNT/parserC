#ifndef INI_PARSER_H_INCLUDED
#define INI_PARSER_H_INCLUDED

#include <stdio.h>

typedef struct IniDocument IniDocument;

typedef enum {
    INI_OK = 0,
    INI_ERR_SYNTAX, /* Syntax Error */
    INI_ERR_ARG,    /* Arguments Error */
    INI_ERR_IO,     /* Input/Output Error */
    INI_ERR_NOMEM   /* Memory Error */
} IniStatus;

/* Lê informações estruturadas em .ini de arquivo ou de qualquer stream */
IniStatus ini_parser_file(const char* filepath, IniDocument **out_doc);
IniStatus ini_parser_stream(FILE* stream, IniDocument **out_doc);

/* busca por seções */
int ini_section_count(const IniDocument *doc);
char* ini_section_name(const IniDocument *doc, const int sec_index);

/* busca por chaves em seções */
int ini_key_count(const IniDocument *doc, const char* section);
int ini_key_count_at(const IniDocument *doc, const int section);
char* ini_key_name_at(const IniDocument *doc, const int section, const int key);
char* ini_key_name(const IniDocument *doc, const char* section, const int key_index);

/* busca por valores a partir de uma seção e uma chave */
char* ini_get_value(const IniDocument *doc, const char* section, const char* key);
char* ini_get_value_at(const IniDocument *doc, const int section, const int key);

/* libera memória utilizada para salvar os dados lidos */
void ini_free(IniDocument *doc);

#endif