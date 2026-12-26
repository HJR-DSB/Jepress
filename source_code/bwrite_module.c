#include<stdio.h>
#include<string.h>
#include<math.h>
#include<malloc.h>

#define MAX_CHAR 128

struct single_char{
        char chr;
        unsigned long int times;
        double fre;
        int pos, parent;
        char code[MAX_CHAR];
    } list[2*MAX_CHAR], temp, check_list[MAX_CHAR]={0};

char char_temp[9]={0};
char int_temp[33]={0};

unsigned char byte=0;
unsigned short count=0;

void cody(int x);
void reverse(char *a);
char *c_char(char a);
char *w_int(unsigned int a);
void write(char buffer[], FILE *wp);
void final_write(FILE *wp);

int main(int argc, char *argv[]){
    int i, j, r_ch;
    for(i=0; i<2*MAX_CHAR; i++){
        list[i].chr = i;
        list[i].times = 0;
        list[i].parent = (list[i].pos = -1);
        list[i].code[0] = '*';
    }

    FILE *fp = fopen(argv[1], "r");                     //Read the file.
    if(fp == NULL){
        printf("<Erorr> Failed to open the file!\n");
        return 1;
    }
    while((r_ch = fgetc(fp)) != EOF){
        list[r_ch].times++;
    }


    for(i=0; i<MAX_CHAR; i++){                               //Sort and calculate.
        for(j=1; j<MAX_CHAR-i; j++){
            if(list[j].times>list[j-1].times){
                temp = list[j];
                list[j] = list[j-1];
                list[j-1] = temp; 
            }
        }
    }

    unsigned long int sum=0;                            //Calculate the sum and frequencies. 
    int tot_char = 0;
    for(i=0; i<MAX_CHAR; i++){
        sum += list[i].times;
    }
    for(i=0; i<MAX_CHAR; i++){
        list[i].fre = list[i].times/(double)sum*100;
    }
    for(i=0; i<MAX_CHAR; i++){
        if(list[i].times!=0)
            tot_char++;
    }

    struct single_char NA, *min_0, *min_1;              //Huffman code.
    NA.fre=100;
    if(tot_char == 0){
        printf("<Erorr> No content is detected!\n");
        return 2;
    }
    if(tot_char == 1){
        list[0].pos = 0;
        list[0].code[0]='1';
        list[0].code[1]='\0';
    }
    for(i=0; i<tot_char-1; i++){
        min_0 = &NA; min_1 = &NA;
        for(j=0; j<tot_char+i; j++){
            if((list[j].fre <= (*min_0).fre) && (list[j].pos == -1)){
                min_0 = &list[j];
            }
        }
        (*min_0).pos = 0;
        (*min_0).parent = tot_char+i;
        for(j=0; j<tot_char+i; j++){
            if((list[j].fre <= (*min_1).fre) && (list[j].pos == -1)){
                min_1 = &list[j];
            }
        }
        (*min_1).pos = 1;
        (*min_1).parent = tot_char+i;
        list[i+tot_char].fre = (*min_0).fre + (*min_1).fre;
    }

    for(i=0; i<tot_char; i++){
        cody(i);
    }
    for(i=0; i<tot_char; i++){
        reverse(list[i].code);
    }

    char *out_path = malloc(sizeof(argv[1]) + 4), *suffix = out_path;    //Make up the dictionary
    strcpy(out_path, argv[1]);
    suffix = out_path + strlen(out_path);
        while(*suffix != '.'){
            *suffix = '\0';
            suffix--;
        }
        strcat(suffix, "jprs");
    FILE *wp = fopen(out_path, "wb");
    if(wp == NULL){
        printf("<Erorr> Failed to create the file!\n");
        return 1;
    }

    write(w_int(sum), wp);                                              //File header
    write(c_char(tot_char), wp);
    for(i=0; i<tot_char; i++){
        write(c_char(list[i].chr), wp);
        write(c_char(strlen(list[i].code)), wp);
        write(list[i].code, wp);
        check_list[list[i].chr].chr = list[i].chr;
        strcpy(check_list[list[i].chr].code, list[i].code);
    }

    rewind(fp);                                                         //Write the file.
    while((r_ch = fgetc(fp)) != EOF){
        write(check_list[r_ch].code, wp);
    }
    final_write(wp);

    printf("<Note> Compression successful.\n");
    printf("<Note> Compression ratio: %.2f%%\n", (double)ftell(wp)/ftell(fp)*100);
    fclose(fp);
    fclose(wp); 

    return 0;
}

void cody(int x){
    if(list[x].parent==-1){
        list[x].code[0] = '\0';
        return;
    }
    else if(list[x].code[0] != '*'){
        return;
    }
    cody(list[x].parent);
    list[x].code[0] = list[x].pos + '0';
    strcat(list[x].code, list[list[x].parent].code);
    return;
}
void reverse(char *a){
    char *p=a, *q=a+strlen(a)-1, temp;
    while(p<q){
        temp = *p;
        *p = *q;
        *q = temp;
        p++; q--;
    }
    return;
}

char *c_char(char a){
    char c_char[9]={0};
    c_char[0]='0';
    unsigned power = pow(2, 6);
    for(int i=1; i<8; i++){
        if(a>=power){
            c_char[i]='1';
            a -= power;
        }
        else{
            c_char[i]='0';
        }
        power /= 2;
    }
    strcpy(char_temp, c_char);
    return char_temp;
}
char *w_int(unsigned int a){
    char w_int[33]={0};
    unsigned int power = pow(2, 31);
    for(int i=0; i<32; i++){
        if(a>=power){
            w_int[i]='1';
            a -= power;
        }
        else{
            w_int[i]='0';
        }
        power /= 2;
    }
    strcpy(int_temp, w_int);
    return int_temp;
}

void write(char buffer[], FILE *wp){
    char *ch=buffer;
    while(*ch!='\0'){
        if(count==8){
            fwrite(&byte, sizeof(unsigned char), 1, wp);
            count=0;
            byte=0;
        }
        byte = (byte << 1) | (*ch - '0');
        ch++;
        count++;
    }
    return;
}
void final_write(FILE *wp){
    if(count != 0){
        byte = (byte << (8-count));
        fwrite(&byte, sizeof(unsigned char), 1, wp);
    }
}