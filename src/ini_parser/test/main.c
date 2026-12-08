#include <stdio.h>
#include <stdlib.h>
#include "ini_parser.h"



int main(void)
{
    IniStatus status;
    IniDocument* iniData = NULL;
    FILE* arqv_ini = NULL;

    status = ini_parser_file("./test/valid_file.ini", &iniData);
    if(status == INI_OK)
    {
        // the section with index 0 is always the default section
        printf("section zero: %s\n", ini_section_name(iniData, 0));

        //printing all
        int section_size = ini_section_count(iniData);
        for(int i = 0; i < section_size; i++){
            printf("[%s]\n", ini_section_name(iniData, i));
            int keys_size = ini_key_count_at(iniData, i);
            for(int j = 0; j < keys_size; j++){
                printf("%s = %s\n", ini_key_name_at(iniData, i, j), ini_get_value_at(iniData, i, j));
            }
        }
        ini_free(iniData);
    }
    iniData = NULL;

    arqv_ini = fopen("./test/invalid_syntax.ini", "r");
    if(arqv_ini != NULL){
        status = ini_parser_stream(arqv_ini, &iniData);
        if(status != INI_OK){
            printf("\nfile: invalid_syntax.ini\n");
            if(status == INI_ERR_ARG) printf("Error invalid arguments\n");
            else if(status == INI_ERR_IO) printf("Error in input/output\n");
            else if(status == INI_ERR_NOMEM) printf("Error no memory\n");
            else if(status == INI_ERR_SYNTAX) printf("Error invalid syntax\n");
        }
        fclose(arqv_ini);
        ini_free(iniData);
        iniData = NULL;
    }
    
    arqv_ini = fopen("./test/invalid_syntax2.ini", "r");
    if(arqv_ini != NULL){
        status = ini_parser_stream(arqv_ini, &iniData);
        if(status != INI_OK){
            printf("\nfile: invalid_syntax2.ini\n");
            if(status == INI_ERR_ARG) printf("Error invalid arguments\n");
            else if(status == INI_ERR_IO) printf("Error in input/output\n");
            else if(status == INI_ERR_NOMEM) printf("Error no memory\n");
            else if(status == INI_ERR_SYNTAX) printf("Error invalid syntax\n");
        }
        fclose(arqv_ini);
        ini_free(iniData);
        iniData = NULL;
    }
    
}