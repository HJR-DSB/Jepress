#include<stdio.h>
#include<math.h>
#include<malloc.h>
#include<string.h>

#define MAX_CHAR 128

struct NODE{
    char chr;
    struct NODE *child_0, *child_1;
} node[2*MAX_CHAR], *temp_node;

char buffer[1024]={0};
int byte=0;

void flush(void);
void load_buffer(FILE *rp);
void wind_buffer(unsigned int n);
unsigned int r_lint(FILE *rp);
char r_char(FILE *rp);

int main(int argc, char *argv[]){
    unsigned long sum;
    int tot_char, i, j;
    for(i=0; i<2*MAX_CHAR; i++){
        node[i].chr = '\0';
        node[i].child_0 = node[i].child_1 = NULL;
    }

    char *file_name=malloc(sizeof(argv[1]));
    strcpy(file_name, argv[1]);
    if(strcmp(file_name+strlen(argv[1])-5, ".jprs") != 0){
        printf("<Error> Unsupported file format!\n");
        return 1;
    }
    else{
        strcpy(file_name+strlen(argv[1])-5, ".txt\0");
    }

    FILE *rp = fopen(argv[1], "rb");
    if(rp == NULL){
        printf("<Error> Failed to open the file!\n");
        return 1;
    }

    sum = r_lint(rp);                                   //Read the file header.
    tot_char = r_char(rp);

    int null_flag=1;                                    //Build the Huffman tree.
    char temp_chr, len;
    for(i=0; i<tot_char; i++){
        temp_chr = r_char(rp);
        len = r_char(rp);
        temp_node = &node[0];
        for(j=0; j<len; j++){
            if(buffer[j] == '0'){
                if((*temp_node).child_0 == NULL){
                    (*temp_node).child_0 = &node[null_flag++];
                }
                temp_node = (*temp_node).child_0;
            }
            else if(buffer[j] == '1'){
                if((*temp_node).child_1 == NULL){
                    (*temp_node).child_1 = &node[null_flag++];
                }
                temp_node = (*temp_node).child_1;
            }
        }
        (*temp_node).chr = temp_chr;
        wind_buffer(len);
    }

    FILE *wp = fopen(file_name, "w");                   //Decompress the file.
    char *reader;
    while(sum-->0){
        load_buffer(rp);
        reader = buffer;
        temp_node = &node[0];
        while((*temp_node).chr == '\0'){
            if(*reader++ == '0'){
                temp_node = (*temp_node).child_0;
            }
            else{
                temp_node = (*temp_node).child_1;
            }
        }
        fprintf(wp, "%c", (*temp_node).chr);
        wind_buffer(reader - buffer);
    }

    printf("<Note> Decompression successful.\n");
    fclose(rp);
    fclose(wp);
    return 0;
}

void flush(void){
    char *p=buffer;
    while(*p != '\0'){
        *p = '\0';
        p++;
    }
    return;
}
void load_buffer(FILE *rp){
    char *temp_s;
    if(byte == EOF){
        return;
    }
    while(strlen(buffer)<=(1024-16)){
        temp_s = malloc(9);
        byte = fgetc(rp);
        for(int i=7; i>=0; i--){
            temp_s[i] = (byte & 1)+'0';
            byte >>= 1;
        }
        *(temp_s+8) = '\0';
        strcat(buffer, temp_s);
        free(temp_s);
    }
    return;
}
void wind_buffer(unsigned int n){
    char *l=buffer, *r=buffer+n;
    if(*r == '\0'){
        flush();
        return;
    }
    while(*r != '\0'){
        *l++ = *r++;
    }
    *l = '\0';
    return;
}
unsigned int r_lint(FILE *rp){
    unsigned int usint=0;
    load_buffer(rp);
    for(int i=0; i<32; i++){
        usint += (buffer[i]-'0')*pow(2, 31-i);
    }
    wind_buffer(32);
    return usint;
}
char r_char(FILE *rp){
    char ch=0;
    load_buffer(rp);
    for(int i=0; i<8; i++){
        ch += (buffer[i]-'0')*pow(2, 7-i);
    }
    wind_buffer(8);
    return ch;
}
