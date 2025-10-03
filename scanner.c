/*
*Projekt: Prekladac jazyka IFJ25
*Soubor: scanner.c
*Autori: xmacekd00 (David Macek),
*/
#include "scanner.h"

//done
reader* reader_init()
{
    reader* r = (reader*)malloc(sizeof(reader));
    if(!r) return NULL;

    r->in=stdin;
    r->has_next_char=0;
    r->next_char=0;

    return r;
}
//done
int rgetc(reader* r)
{
    if(r->has_next_char)
    {
        r->has_next_char=0;
        return r->next_char;
    }
    else return fgetc(r->in);
}
//done
int rungetc(reader* r,int c)
{
    if(!r) return 99;

    r->has_next_char=1;
    r->next_char=c;
    return 0;
}
//done
void reader_dispose(reader* r)
{
    if(!r) return;

    r->in=NULL;
    r->has_next_char=0;
    r->next_char=0;
    free(r);
    r=NULL;
}
//done
raw_token* raw_token_init()
{
    raw_token* rt = (raw_token*)malloc(sizeof(raw_token));
    if(!rt) return NULL;

    rt->free_index=0;
    rt->max_index=0;
    rt->str=(char*)malloc(2*sizeof(char));
    if(!rt->str)
    {
        free(rt);
        return NULL;
    }
    else return rt;
}
//done
void raw_token_dispose(raw_token* rt)
{
    if(!rt) return;
    
    free(rt->str);
    rt->str=NULL;
    rt->free_index=0;
    rt->max_index=0;
    free(rt);
}
//done
int raw_token_addchar(raw_token* rt, char c)
{
    if(!rt || !rt->str) return 99;

    //check if bigger capacity is needed
    if(rt->free_index==rt->max_index+1)
    {
        unsigned new_size = (rt->max_index+2)*2;
        char* new_arr = (char*)realloc(rt->str,new_size);
        if(!new_arr) return 99;

        rt->str=new_arr;
        rt->max_index=new_size-2;
    }

    //add item and /0 to string
    rt->str[rt->free_index]=c;
    rt->str[rt->free_index+1]='\0';
    (rt->free_index)++;

    return 0;
}
//done
int raw_token_remove_last(raw_token* rt)
{
    if(!rt || !rt->str) return 99;
    if(rt->free_index==0) return 99;
    rt->str[rt->free_index-1]='\0';
    (rt->free_index)--;

    return 0;
}

void key_word_check()
{
    return;
}
//done
char_type get_char_type(char c)
{
    if(c=='0') return CT_ZERO;
    else if(c>='1' && c<='9') return CT_NON_ZERO_NUM;
    else if(c=='I') return CT_LETTER_I;
    else if((c>='a' && c<='z') || (c>='A' && c<='Z')) return CT_NON_I_LETTER;
    else if(c=='_') return CT_UNDERSCORE;
    else if(c=='"') return CT_DOUBLE_QUOTE;
    else if(c=='=') return CT_EQ_SIGN;
    else if(c=='!') return CT_EXCL_MARK;
    else if(c=='/') return CT_SLASH;
    else if(c=='<') return CT_LESSER;
    else if(c=='>') return CT_GREATER;
    else if(c=='+' || c=='-' || c=='*' || c=='(' || c==')' || c=='\n' ||
            c=='{' || c=='}' || c==',' || c=='.') return CT_OTHER_SPECIAL_CHARS;
    else return CT_INVALID_CHAR;
}
//done
int not_state(token_t* token,reader* reader)
{
    if(!token) return 99;

    int err_code=raw_token_addchar(token->rt,'!');
    if(err_code) return err_code;

    int c = rgetc(reader);

    //check if next char is '=', which means valid 'not equal' operator
    if(c=='=')
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        token->type=TT_NOT_EQUAL;
        return 0;
    }
    //invalid 'not equal' operator, push back char and return invalid token
    else
    {
        rungetc(reader,c);
        token->type=TT_INVALID;
        return 1;
    }
    return 99;
}
//done
int lesser_state(token_t* token, reader* reader)
{
    if(!token || !reader) return 99;

    int err_code=raw_token_addchar(token->rt,'<');
    if(err_code) return err_code;

    int c = rgetc(reader);

    //check if next char is '=', which means LoE operator
    if(c=='=')
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        token->type=TT_LESSER_EQ;
        return 0;
    }
    //valid lesser operator, push back char and set token type to greater
    else
    {
        rungetc(reader,c);
        token->type=TT_LESSER;
        return 0;
    }
    return 99;
}
//done
int greater_state(token_t* token, reader*reader)
{
    if(!token || !reader) return 99;

    int err_code=raw_token_addchar(token->rt,'>');
    if(err_code) return err_code;

    int c = rgetc(reader);

    //check if next char is '=', which means GoE operator
    if(c=='=')
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        token->type=TT_GREATER_EQ;
        return 0;
    }
    //valid greater operator, push back char and set token type to greater
    else
    {
        rungetc(reader,c);
        token->type=TT_GREATER;
        return 0;
    }
    return 99;
}
//done
int is_equal_state(token_t* token)
{
    //null pointer check
    if(!token || !token->rt ) return 99;
    
    //add character '=' to the raw token string 
    int err_code=raw_token_addchar(token->rt,'=');
    if(err_code) return err_code;
    token->type=TT_EQUAL;
    return 0;
}
//done
int assignment_state(token_t* token,reader* reader)
{
    if(!token || !reader) return 99;

    //add '=' character to the raw token string
    int err_code=raw_token_addchar(token->rt,'=');
    if(err_code) return err_code;

    int c = rgetc(reader);
    //check if next character is '='
    if(c == '=')
    {
        int err_code= is_equal_state(token);
        return err_code;
    }
    else
    {
        //push back the character and set token->type= asignment
        rungetc(reader,c);
        token->type=TT_ASSIGN;
        return 0;
    }
}
//done
int special_char_state(token_t* token, char current_char)
{
    if(!token) return 99;
    int err_code = raw_token_addchar(token->rt,current_char);
    if(err_code) return err_code;

    switch(current_char)
    {
        case'+':
            token->type=TT_PLUS;
            return 0;
        case'-':
            token->type=TT_MINUS;
            return 0;
        case'*':
            token->type=TT_MUL;
            return 0;
        case')':
            token->type=TT_RPAR;
            return 0;
        case'(':
            token->type=TT_LPAR;
            return 0;
        case'{':
            token->type=TT_L_CURLY_BR;
            return 0;
        case'}':
            token->type=TT_R_CURLY_BR;
            return 0;
        case',':
            token->type=TT_COMMA;
            return 0;
        case'.':
            token->type=TT_DOT;
            return 0;
        case '\n':
            token->type=TT_EOL;
            return 0;
        default:
            token->type=TT_INVALID;
            return 99;
    }
    return 99;
}

int slash_state(token_t* token, int* current_char)
{
    token=token;
    current_char=current_char;
    return 99;
}

int single_line_string_state(token_t* token, reader* reader, int c)
{
    token=token;
    reader=reader;
    return 99;
}

int multi_line_string_state(token_t* token, reader* reader)
{
    int err_code=0;
    int c = rgetc(reader);
    int quotes_in_a_row=0;
    while(quotes_in_a_row<3)
    {
        if(c=='"')
        {
            quotes_in_a_row++;
            err_code=raw_token_addchar(token->rt,'"');
            if(err_code) return err_code;
        }
        else if(c=='\t'|| c=='\n' || (c>=32 && c<'"') || (c>'"' && c<=126))
        {
            quotes_in_a_row=0;   
            err_code=raw_token_addchar(token->rt,c);
            if(err_code) return err_code;
        }
        else
        {
            rungetc(reader,c);
            token->type=TT_INVALID;
            return 1;
        }
    }
    //remove last 3 '"' characters from the string
    for(int i=0;i<3;i++) err_code=raw_token_remove_last(token->rt);
    if(err_code) return err_code;
    //post process string
    
    return 0;
}

int double_q_state(token_t* token, reader* reader)
{
    int err_code=0;

    if(!token || !reader || !token->rt) return 99;

    int c = rgetc(reader);
    //first letter of string
    if(c!='"')
    {
        err_code=single_line_string_state(token,reader,c);
        return err_code;
    }

    c = rgetc(reader);
    //multi line string
    if(c=='"')
    {
        err_code=multi_line_string_state(token,reader);
        return err_code;
    }
    //empty string
    else
    {
        rungetc(reader,c);
        err_code=raw_token_addchar(token->rt,'\0');
        if(err_code) return err_code;
        token->type=TT_STRING;
        return 0;
    }
}
//done
int id_final_state(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt) return 99;
    //add characters to token string till non valid char is found
    int err_code=0;
    int c= rgetc(reader);
    while((c>='a' && c<='z' )|| (c>='A' && c<='Z') || (c>='0' && c<='9') || (c=='_'))
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        c=rgetc(reader);
    }
    rungetc(reader,c);
    key_word_check();
    return 0;
}
//done
int underscore_state(token_t* token,reader* reader)
{
    if(!token || !reader || !token->rt) return 99;

    //add '_' character to token string
    int err_code=raw_token_addchar(token->rt,'_');
    if(err_code) return err_code;

    int c = rgetc(reader);
    //check if next char is '_' (path to valid global id)
    if(c=='_')
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;

        c= rgetc(reader);
        //check if the next character is allowed in global id
        if((c>='a' && c<='z') || (c>='A' && c<='Z' )|| (c>='0' && c<='9') || c=='_')
        {
            err_code = raw_token_addchar(token->rt,c);
            if(err_code) return err_code;
            token->type=TT_GLOBAL_ID;
           
            err_code=id_final_state(token,reader);
            return err_code;
            
        }
        else
        {
            rungetc(reader,c);
            token->type=TT_INVALID;
            return 1;
        }
    }
    else
    {
        rungetc(reader,c);
        token->type=TT_INVALID;
        return 1;
    }
}
//done
int non_letter_I_state(token_t* token, reader* reader, char c)
{
    if(!token || !reader || !token->rt) return 99;

    //add first letter to the local id string
    int err_code=raw_token_addchar(token->rt,c);
    if(err_code) return err_code;
    token->type=TT_LOCAL_ID;
    err_code=id_final_state(token,reader);
    return err_code;
}
//done
int letter_I_state(token_t* token, reader* reader)
{
    if(!token || !reader || !token->rt) return 99;

    //add 'I' to the raw token string
    int err_code=raw_token_addchar(token->rt,'I');
    if(err_code) return err_code;

    int c = rgetc(reader);
    //if next letter is not 'f', token is local id
    if(c!='f')
    {
        rungetc(reader,c);
        token->type=TT_LOCAL_ID;
        err_code=id_final_state(token,reader);
        return err_code;
    }

    //add 'I' to the raw token string
    err_code=raw_token_addchar(token->rt,'f');
    if(err_code) return err_code;

    c=rgetc(reader);
    //if next letter is not 'j', token is local id
    if(c!='j')
    {
        rungetc(reader,c);
        token->type=TT_LOCAL_ID;
        err_code=id_final_state(token,reader);
        return err_code;
    }

    //add 'I' to the raw token string
    err_code=raw_token_addchar(token->rt,'j');
    if(err_code) return err_code;

    c=rgetc(reader);
    //skip all white spaces (' ', '\t')
    while(c==' '|| c=='\t')
    {
        c=rgetc(reader);
    }
    //if next char is not '.', token is local id
    if(c!='.')
    {
        rungetc(reader,c);
        token->type=TT_LOCAL_ID;
        err_code=id_final_state(token,reader);
        return err_code;
    }

    //add '.' to the raw token string
    err_code=raw_token_addchar(token->rt,'I');
    if(err_code) return err_code;

    c=rgetc(reader);
    //skip all white spaces (' ', '\t')
    while(c==' '|| c=='\t') c=rgetc(reader);

    //if next character is a letter, token is Ifj function
    if((c>='a' && c<='z') || (c>='A' && c<='Z'))
    {
        err_code=raw_token_addchar(token->rt,c);
        if(err_code) return err_code;
        token->type=TT_IFJ_FUNCTION;
        err_code=id_final_state(token,reader);
        return err_code;
    }
    //token is invalid call of Ifj function
    else
    {
        rungetc(reader,c);
        token->type=TT_INVALID;
        return 1;
    }
}

int non_zero_num_state(token_t* token, int* current_char)
{
    token=token;
    current_char=current_char;
    return 1;
}

int zero_num_state(token_t* token, int* current_char)
{
    token=token;
    current_char=current_char;
    return 1;
}


int get_token(token_t* token, reader* reader)
{   if(!token || !reader) return 99;
    token->rt=raw_token_init();
    if(!token->rt) return 99;

    token->type=TT_INVALID;

    int current_char = rgetc(reader);

    //first token character is end of file
    if(current_char== EOF)
    {
        token->type=TT_END_OF_FILE;
        return 0;
    }
    //skip all white spaces (' ', '\t')
    while(current_char==' ' || current_char=='\t')
    {
        current_char=rgetc(reader);
        if(current_char==EOF)
        {
            token->type=TT_END_OF_FILE;
            return 0;
        }
    }

    char_type current_char_type = get_char_type((char)current_char);
    int err_code=0;

    switch(current_char_type)
    {
        case(CT_ZERO):
            err_code=zero_num_state(token,&current_char);
            break;

        case(CT_NON_ZERO_NUM):
            err_code=non_zero_num_state(token,&current_char);
            break;

        case(CT_LETTER_I):
            err_code=letter_I_state(token,reader);
            break;

        case(CT_NON_I_LETTER):
            err_code=non_letter_I_state(token,reader,(char)current_char);
            break;

        case(CT_UNDERSCORE):
            err_code=underscore_state(token,reader);
            break;

        case(CT_DOUBLE_QUOTE):
            err_code=double_q_state(token,&current_char);
            break;

        case(CT_SLASH):
            err_code=slash_state(token,&current_char);
            break;

        case(CT_OTHER_SPECIAL_CHARS):
            err_code=special_char_state(token,(char)current_char);
            break;

        case(CT_EQ_SIGN):
            err_code=assignment_state(token,reader);
            break;

        case(CT_EXCL_MARK):
            err_code=not_state(token,reader);
            break;

        case(CT_GREATER):
            err_code=greater_state(token,reader);
            break;

        case(CT_LESSER):
            err_code=lesser_state(token,reader);
            break;

        case(CT_INVALID_CHAR):
            err_code=1;
            token->type=TT_INVALID;
            break;

        default:
            err_code=99;
            token->type=TT_INVALID;
            break;
    }
    if(err_code)
    {
        token->type=TT_INVALID;
        raw_token_dispose(token->rt);
        token->rt=NULL;
    }
    
    return err_code;
}