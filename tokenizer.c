#include "tokenizer.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "token.h"

void token_reader(char* filename, Linked_list *lst, Token_types *tt){
    FILE* input = fopen(filename, "r");
    struct Node *node = get_first(lst);

    if(input != NULL){
        char buffer[25];
        int read = 0;
        int num = 0;
        Token *token;

        while (read != EOF){
            read = fgetc(input);
            if(is_alpha_num(read)){
                buffer[num] = read;
                num++;
            }

            else{
                if(num > 0){
                    token = token_create();
                    buffer[num] = '\0';

                    if(is_keyword(tt, buffer)){
                        update_token_type(token, "Keyword", num);
                    }

                    else if(is_type(tt, buffer)){
                        update_token_type(token, "Type", 5);
                    }

                    else if(is_IntLit(buffer, num)){
                        update_token_type(token, "Int_Lit", 8);
                    }

                    else if(is_FloatLit(buffer, num)){
                        update_token_type(token, "Float_Lit", 10);
                    }

                    else if(is_bool(buffer, num)){
                        update_token_type(token, "bool", 5);
                    }
                    
                    else{
                        update_token_type(token, "Identifier", 11);
                    }

                    update_token_data(token, buffer, num);
                    list_insert(token, "token", node);
                    num = 0;
                }

                if(read == '(' || read == ')' || read == ',' || read == ';' || read == '=' || read == '{' || read == '}' || read == '+' || read == '-' || read == '*' || read == '/' || read == '<' || read == '>'){//TODO handling in here similar to isKeyword
                    token = token_create();
                    if(buffer[0] == '=' && read == '='){//case för == eftersom det är två operatorer. != och liknande kan hanteras ovan
                        struct Node *delete = get_head(lst)->previous;
                        struct Node *temp = get_head(lst)->previous->previous;
                        get_head(lst)->previous = temp;
                        temp->next = get_head(lst);
                        remove_node(delete);
                        buffer[1] = '=';
                        buffer[2] = '\0';
                        num = 3;   
                    }

                    else if(buffer[0] == '!' && read == '='){
                        buffer[1] = '=';
                        buffer[2] = '\0';
                        num = 3;   
                    }

                    else{
                        buffer[0] = read;
                        buffer[1] = '\0';
                        num = 2;
                    }
                    
                    update_token_type(token, buffer, num);
                    update_token_data(token, buffer, num);
                    if(is_operator(tt, buffer)){
                        set_is_operator(token, true);
                    }
                    list_insert(token, "token", node);
                    if(num == 3){
                        buffer[0] = ' ';
                    }
                    num = 0;
                }

                if(read == '!'){
                    buffer[0] = read;
                }

                if(read == ' ' || read == '\t' || read == '\n' || read == '\r'){
                    buffer[0] = read;
                }
                
            }
        }
        fclose(input);
    }

    else{
        printf("Could not open file");
        fclose(input);
    }
}

bool is_alpha_num(int check){
    if(check >= 48 && check <= 57){
        return true;
    }

    else if(check >= 65 && check <= 90){
        return true;
    }

    else if(check >= 97 && check <= 122){
        return true;
    }

    return false;
}

bool is_bool(char *str, int length){
    if(strcmp(str, "true") == 0){
        return true;
    }

    else if(strcmp(str, "false") == 0){
        return true;
    }

    else{
        return false;
    }
}

bool is_IntLit(char *str, int length){
    bool check = true;

    for (int i = 0; i < length; i++){
        if((str[i] < 48 || str[i] > 57)){
            check = false;   
        }
    }
    return check;
}

bool is_FloatLit(char *str, int length){
    bool check = true;
    int point_cnt = 0;

    for (int i = 0; i < length; i++){
        if((str[i] < 48 || str[i] > 57)){
            if(str[i] != '.' || (str[i] == '.' && point_cnt > 0)){
                check = false;
            }
        }
        if(str[i] == '.'){
            point_cnt++;
        }
    }
    return check;
}