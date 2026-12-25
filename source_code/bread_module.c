#include<stdio.h>
#include<math.h>

#define MAX_CHAR 128

struct NODE{
    char chr;
    struct NODE *child_0, *child_1;
} node[2*MAX_CHAR];

char buffer[1024]={0};
unsigned char byte=0;

void flush(char buffer[]);
unsigned int r_lint(FILE *rp);

int main(int argc, char *argv[]){
    unsigned long sum;
    int r_count, i;
    for(i=0; i<2*MAX_CHAR; i++){
        node[i].chr = '\0';
        node[i].child_0 = node[i].child_1 = NULL;
    }

    FILE *rp = fopen(argv[1], "rb");
    if(rp == NULL){
        printf("Failed to open the file!\n");
        return 1;
    }

    sum = r_lint(rp);
    fread(&r_count, sizeof(char), 1, rp);

    printf("%lu, %d\n", sum, r_count);
    fclose(rp);
    return 0;
}

void flush(char buffer[]){
    char *p=buffer;
    while(*p != '\0'){
        *p = '\0';
        p++;
    }
    return;
}
unsigned int r_lint(FILE *rp){
    unsigned int usint=0;
    int i, j;
    for(i=0; i<4; i++){
        byte = fgetc(rp);
        for(j=7; j>=0; j--){
            buffer[8*i+j] = byte | 0;
            byte >>= 1;
        }
    }
    for(i=0; i<32; i++){
        usint += buffer[i] * pow(2, 31-i);
    }
    flush(buffer);
    return usint;
}
