#include "ast_node.h"

NodeProgram *createProgramNode(Linked_list *lst, Arena *a){//4 mb
    NodeProgram *program = (NodeProgram *) arena_alloc(a, sizeof(NodeProgram));
    program->main = createMainNode(lst, a);
    return program;
}

NodeFunction *createMainNode(Linked_list *lst, Arena *a) {//TODO error handle this
    FILE *tihi = fopen("test_out.txt", "w");
    NodeFunction *mainNode = parse_function(lst, a, tihi, "main", NULL);
    
    return mainNode;
}

NodeExpr *parse_decl_expr(NodeExpr *value, Token *next, Arena *a, int x, Linked_list *lst, FILE *tihi, NodeFunction *mainNode, int *is_var){//TODO this might need a rename
    while(strcmp(next->data, ";") != 0){
        if(!get_is_operator(next)){
            value = parse_expr(0, lst, x, a, is_var, NULL, tihi);
        }

        else{
            int pres = check_presedence(next->data);
            value = parse_expr(pres, lst, x, a, is_var, value, tihi);
        }
        next = peek(x, lst);
    }

    return value;
}

//parses a function in the parse main function branch
NodeExpr *parse_func(NodeExpr *value, Token *next, Arena *a, int x, Linked_list *lst, FILE *tihi, NodeFunction *mainNode, int *is_var){
    value = createExprNode(next, EXPR_FUNCTION_CALL, a);
    char *function_name = next->data;

    while (strcmp(next->data, ";") != 0){
        consume(x, lst);
        next = peek(x, lst);
    }

    consume(x, lst);
    if(get(mainNode->hash, function_name) == NULL){//ensures that a function can get called multiple times
        NodeFunction *func = parse_function(lst, a, tihi, function_name, mainNode);
        struct Node *pos = get_head(mainNode->functions);                    
        list_insert(function_name, "func", pos);
        insert(mainNode->hash, function_name, func);
    }

    *is_var = 2;//Betyder att det är ett funktionsanrop
    return value;
}

NodeFunction *parse_function(Linked_list *lst, Arena *a, FILE *out, char *function_name, NodeFunction *mainNode){//TODO debatable om tihi måste åka med hela tiden?
    //printf("Top of ParseFunction: %s\n", function_name);
    NodeFunction *func = (NodeFunction *) arena_alloc(a, sizeof(NodeFunction));
    func->name = function_name;
    func->children = create_list();//TODO dont remember but think also needs removal?
    func->hash = create_hashtable(10);//TODO this will be removed
    func->ints = 0;
    if(mainNode == NULL){
        func->functions = create_list();
        mainNode = func;
    }
    int x = peek_until_function_definition(function_name, lst);
    Token *tok = peek(x, lst);
    printf("Function: %s\n", function_name);
    if(strcmp(tok->data, function_name) == 0){
        printf("Function: %s\n", function_name);
        consume(x, lst);
    }

    else{
        perror("Function not found: ");//TODOFix how to send an argument here
        return NULL;
    }

    tok = peek(x, lst);
    if(strcmp(tok->data, "(") == 0){
        consume(x, lst);
    }

    else{
        perror("Function structure!");
        return NULL;
    }

    tok = peek(x, lst);
    if(strcmp(tok->data, "int") == 0){//TODO add here for more function return types
        consume(x, lst);
        func->returnType = TYPE_INT;
    }

    tok = peek(x, lst);
    if(strcmp(tok->data, ",") == 0){
        //TODO handle args to main here
    }

    else if(strcmp(tok->data, ")") == 0){
        consume(x, lst);
    }

    tok = peek(x, lst);
    if(strcmp(tok->data, "{") == 0){
        consume(x, lst);
    }

    tok = peek(x, lst);
    parse_block(lst, func->children, a, x, out, func, mainNode, tok);

    return func;
}

void parse_block(Linked_list *lst, Linked_list *children, Arena *a, int x, FILE *out, NodeFunction *func, NodeFunction *mainNode, Token *tok){
    while ( strcmp(tok->data, "}") != 0){
        int is_var = 0;
        if(strcmp(tok->type, "Type") == 0){
            NodeStmnt *decl;
            if(strcmp(tok->data, "int") == 0 || strcmp(tok->data, "bool") == 0){
                TypeKind type;
                if(strcmp(tok->data, "int") == 0){
                    type = TYPE_INT;
                }

                else if(strcmp(tok->data, "bool") == 0){
                    type = TYPE_BOOL;
                }
                consume(x, lst);
                printf("Right before error: %s\n", tok->data);
                tok = peek(x, lst);
                if(strcmp(tok->type, "Identifier") == 0){
                    NodeExpr *ident = createExprNode(tok, EXPR_VARIABLE, a);
                    consume(x, lst);
                    tok = peek(x, lst);
                    NodeExpr *value = NULL;
                    if(strcmp(tok->data, "=") == 0){
                        consume(x, lst);
                        Token *next = peek(x, lst);
                        Token *next_next = peek(x+1, lst);
                        FILE *tihi = fopen("test_out.txt", "w");
                        if (strcmp(next->type, "Identifier") == 0 && strcmp(next_next->data, "(") == 0){
                            value = parse_func(value, next, a, x, lst, tihi, mainNode, &is_var);
                        }

                        else{
                            value = parse_decl_expr(value, next, a, x, lst, tihi, mainNode, &is_var);
                        }
                    }

                    else if(strcmp(tok->data, ";") == 0){
                        consume(x, lst);
                    }
                    
                    decl = createStmntNodeDec(type, ident, a, is_var);
                    func->ints++;
                    if(value != NULL){
                        decl->data.declaration.value = value;
                    }
                }

                else{
                    printf("Actually got: %s\n", tok->data);
                    perror("Expected Identifier!");//TODO how does this propegate/get handled?
                }
            }

            else if(strcmp(tok->data, "if") == 0){
                consume(x, lst);
                tok = peek(x, lst);
                if(strcmp(tok->data, "(") == 0){
                    NodeExpr *condition = NULL;
                    consume(x, lst);
                    tok = peek(x, lst);
                    FILE *tihi = fopen("test_out.txt", "w");//TODO DEBATABLE THIS THING
                    condition = parse_decl_expr(condition, tok, a, x, lst, tihi, mainNode, &is_var);
                    NodeStmnt *if_node = createStmntIf(condition, a, is_var);
                    while ( strcmp(tok->data, "}") != 0){//TODO should parse until 
                        //TODO we need parts of the function parse code in here but not the part creating the function pre-amble
                        //TODO WE ARE HERE
                    }
                }

                else{
                    perror("If syntax!");
                }
            }
            
            struct Node *pos = get_head(children);
            list_insert(decl, "stmnt", pos);
        }

        else if(strcmp(tok->type, "Identifier") == 0){
            //TODO this third
        }

        else if(strcmp(tok->type, "Keyword") == 0){
            //TODO this next since return is a keyword
            if(strcmp(tok->data, "return") == 0){//TODO rework this to be in a loop to parse expression returns + use constant folding checks
                consume(x, lst);
                tok = peek(x, lst);
                NodeExpr *expr;
                if(strcmp(tok->type, "Identifier") == 0){
                    is_var = 1;
                    expr = createExprNode(tok, EXPR_VARIABLE, a);
                    consume(x, lst);
                }

                else if(strcmp(tok->type, "Int_Lit") == 0){
                    expr = createExprNode(tok, EXPR_INT_LITERAL, a);
                    consume(x, lst);
                }

                NodeStmnt *ret = createStmntNodeRet(expr, a, is_var);
                struct Node *pos = get_head(children);
                list_insert(ret, "stmnt", pos);
            }

        }
        
        tok = peek(x, lst);
        if(strcmp(tok->data, ";") == 0){
            consume(x, lst);
        }
        
    }
}

//Parses one expression e.g the hard part of a statement until ; is found and returns. 
NodeExpr *parse_expr(int presedence, Linked_list *lst, int offset, Arena *a, int *is_var, NodeExpr *created, FILE *out){
    NodeExpr *lhs;
    Token *data = peek(offset, lst);
    printf("Data: %s\n", data->data);

    if(created == NULL){
        if (get_is_operator(data)) {
            perror("Expected expression but found operator");
            return NULL;
        }

        consume(offset, lst);

        if(strcmp(data->type, "Identifier") == 0){
            *is_var = 1;
            lhs = createExprNode(data, EXPR_VARIABLE, a);
        }

        else{
            if(strcmp(data->type, "Int_Lit") == 0){
                printf("here med %s\n", data->data);
                lhs = createExprNode(data, EXPR_INT_LITERAL, a);
            }

            else if(strcmp(data->type, "bool") == 0){
                lhs = createExprNode(data, EXPR_BOOL_LITERAL, a);
            }
        }
    }

    else{
        lhs = created;
    }

    while(true){
        Token *next = peek(offset, lst);
        Token *next_next;
        if(strcmp(next->data, ";") == 0){
            return lhs;
        }

        if(*is_var == 0 && strcmp(next->type, "Identifier") == 0){
            *is_var = 1;
        }

        if(created != NULL){
            consume(offset, lst);
            next_next = peek(offset, lst);
        }

        int pres = check_presedence(next->data);
        if(created == NULL && presedence >= pres){
            return lhs; 
        }

        else if(created != NULL && presedence >= pres){
            char *operator = next->data;
            consume(offset, lst);
            NodeExpr *r;
            if(strcmp(next_next->type, "Identifier") == 0){
                *is_var = 1;
                r = createExprNode(next_next, EXPR_VARIABLE, a);
            }

            else{
                r = createExprNode(next_next, EXPR_INT_LITERAL, a);
            }

            if(lhs->type == EXPR_BINARY_OP){
                Token *x = peek(offset, lst);
                int y = check_presedence(x->data);
                if(y >= check_presedence(operator)){
                    r = parse_expr(y, lst, offset, a, is_var, r, out);
                }
            }
            
            NodeExpr *binary = createExprNode(next, EXPR_BINARY_OP, a);
            if(strcmp(binary->data.binaryOp.oper, "0") == 0){
                binary->data.binaryOp.left = lhs;
                binary->data.binaryOp.oper = operator;
                binary->data.binaryOp.right = r;

                return binary;   
            }
        }

        else{
            char *operator = next->data;
            consume(offset, lst);
            
            //TODO CHECK if it is an operator
            NodeExpr *rhs = parse_expr(pres, lst, offset, a, is_var, created, out);
            if(rhs->type == EXPR_BINARY_OP){
                Token *x = peek(offset, lst);
                int y = check_presedence(x->data);
                if(y > check_presedence(operator)){
                    rhs = parse_expr(y, lst, offset, a, is_var, rhs, out);
                }
            }
            
            //TODO error check rhs
            
            NodeExpr *binaryop  = createExprNode(next, EXPR_BINARY_OP, a);
            if(strcmp(binaryop->data.binaryOp.oper, "0") == 0){
                binaryop->data.binaryOp.left = lhs;
                binaryop->data.binaryOp.oper = operator;
                binaryop->data.binaryOp.right = rhs;
                printf("Stmnt: %d %s %d\n", lhs->data.int_literal.intValue, operator, rhs->data.int_literal.intValue);
                return binaryop;   
            }
        }
    }

    if(strcmp(data->data, ";") == 0){
        return NULL;
    }

    return NULL;
}

int check_presedence(char *data){
    if(strcmp(data, "+") == 0){
        return 2;
    }

    else if(strcmp(data, "-") == 0){
        return 2;
    }

    else if(strcmp(data, "*") == 0 || strcmp(data, "/") == 0){
        return 3;
    }

    else if(strcmp(data, "<") == 0 || strcmp(data, ">") == 0 || strcmp(data, "==") == 0 || strcmp(data, "!=") == 0){
        return 1;
    }

    else{
        return 0;
    }
}

//TODO Create normal function Node

NodeStmnt *createStmntNodeDec(TypeKind type, NodeExpr *ident, Arena *a, int is_const){
    NodeStmnt *stmnt = (NodeStmnt *) arena_alloc(a, sizeof(NodeStmnt));
    stmnt->type = STMNT_DECLARATION;
    stmnt->data.declaration.type = type;
    stmnt->data.declaration.ident = ident;
    stmnt->is_const = is_const;
    
    return stmnt;
}

NodeStmnt* createStmntNodeAss(TypeKind type, NodeExpr *ident, NodeExpr *value, Arena *a, int is_const){
    NodeStmnt *stmnt = (NodeStmnt *) arena_alloc(a, sizeof(NodeStmnt));
    stmnt->type = STMNT_ASSIGNMENT;
    stmnt->data.assign.ident = ident;
    stmnt->data.assign.type = type;
    stmnt->data.assign.value = value;
    stmnt->is_const = is_const;

    return stmnt;
}

NodeStmnt* createStmntNodeRet(NodeExpr *expr, Arena *a, int is_const){
    NodeStmnt *stmnt = (NodeStmnt *) arena_alloc(a, sizeof(NodeStmnt));
    stmnt->type = STMNT_RETURN;
    stmnt->data.ret = expr;
    stmnt->is_const = is_const;

    return stmnt;
}

NodeStmnt* createStmntIf(NodeExpr *expr, Arena *a, int is_const){
    NodeStmnt *stmnt = (NodeStmnt *) arena_alloc(a, sizeof(NodeStmnt));
    stmnt->type = STMNT_IF;
    stmnt->is_const = is_const;
    stmnt->data.if_stmnt.children = create_list();
    stmnt->data.if_stmnt.condition = expr;

    return stmnt;
}

NodeExpr* createExprNode(Token *token, int type, Arena *a){
    NodeExpr *expr = (NodeExpr *) arena_alloc(a, sizeof(NodeExpr));//
    expr->type = type;

    switch (expr->type){
    case EXPR_INT_LITERAL:
        expr->data.int_literal.intValue = tokenGetInt(token);
        break;
    
    case EXPR_VARIABLE:
        expr->data.identifier.varName = token->data;
        break;
    
    case EXPR_FLOAT_LITERAL:

        break;

    case EXPR_CHAR_LITERAL:

        break;

    case EXPR_FUNCTION_CALL:
        expr->data.identifier.varName = token->data;
        break;

    case EXPR_STRING_LITERAL:
        break;
    
    case EXPR_BINARY_OP:
        expr->data.binaryOp.oper = "0";
        break;

    case EXPR_BOOL_LITERAL:
        expr->data.bool_literal.boolValue = token->data;
        break;
    default:
        break;
    }

    return expr;
}

void print_ast(NodeFunction *root, int type){
    printf("PRINTING\n");
    if (type == 0){
        struct Node *head = get_head(root->children);
        struct Node *walk = get_first(root->children);

        while(walk != head){
            NodeStmnt *stmnt = (NodeStmnt *) walk;
            print_stmnt(stmnt);
            walk = walk->next;
        }
    }

    else if(type == 1){
        //TODO print if root is main or smth else having functions as children
        struct Node *head = get_head(root->children);
        struct Node *walk = get_first(root->children);

        while(walk != head){
            if(strcmp(walk->data_type, "func") == 0){
                NodeFunction *func = (NodeFunction *) walk->data;
                print_ast(func, 1); //We write type 1 since we cannot know and this is secure for now
                walk = walk->next;
            }

            else if(strcmp(walk->data_type, "stmnt") == 0){
                NodeStmnt *stmnt = (NodeStmnt *) walk->data;
                print_stmnt(stmnt);
                walk = walk->next;   
            }
        }
    }
    
}

void print_stmnt(NodeStmnt *stmtn){
    if(stmtn->type == STMNT_ASSIGNMENT){
        printf("ASSIGN\n");
        print_expr(stmtn->data.assign.ident);
        print_expr(stmtn->data.assign.value);
        printf("\n");
    }

    else if(stmtn->type == STMNT_DECLARATION){
        printf("DECLARE\n");
        print_expr(stmtn->data.declaration.ident);
        printf(" = ");
        print_expr(stmtn->data.declaration.value);
        printf("\n");
    }

    else if(stmtn->type == STMNT_RETURN){
        printf("RETURN\n");
        print_expr(stmtn->data.ret);
        printf("\n");
    }
}

void print_expr(NodeExpr *expr){//TODO we could try doing some clacing here to see if we can use this to parse the expression?
    if(expr->type == EXPR_INT_LITERAL){
        printf("%d", expr->data.int_literal.intValue);
    }

    else if(expr->type == EXPR_FLOAT_LITERAL){
        printf("%f", expr->data.float_literal.floatValue);
    }

    else if(expr->type == EXPR_STRING_LITERAL){
        printf("%s", expr->data.string_literal.stringValue);
    }

    else if(expr->type == EXPR_CHAR_LITERAL){
        printf("%c", expr->data.char_literal.charValue);
    }

    else if(expr->type == EXPR_BINARY_OP){
        printf("(");
        print_expr(expr->data.binaryOp.left);
        printf("%s", expr->data.binaryOp.oper);
        print_expr(expr->data.binaryOp.right);
        printf(")");
    }

    else if(expr->type == EXPR_VARIABLE){
        printf("%s", expr->data.identifier.varName);
    }

    else if(expr->type == EXPR_FUNCTION_CALL){
        printf("%s()", expr->data.identifier.varName);
    }
}