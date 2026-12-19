#include<stdio.h>
#include<string.h>

struct single_char{
        char chr;
        unsigned long int times;
        double fre;
        int pos, parent;
        char code[128];
    } list[256], temp;
char s_temp[9];

void cody(int x);
void reverse(char *a);
char *c_char(char a);
char *c_int(unsigned int a);

int main(void){
    int i, j, r_ch;
    for(i=0; i<256; i++){
        list[i].chr = i;
        list[i].times = 0;
        list[i].parent = (list[i].pos = -1);
        list[i].code[0] = '*';
    }

    FILE *fp = fopen("D:\\Code\\Jepress\\sample\\text_1.txt", "r");                     //Read the file.
    if(fp == NULL){
        printf("Failed to open the file!\n");
        return 1;
    }
    while((r_ch = fgetc(fp)) != EOF){
        list[r_ch].times++;
    }
    fclose(fp);

    for(i=0; i<128; i++){                               //Sort and calculate.
        for(j=1; j<128-i; j++){
            if(list[j].times>list[j-1].times){
                temp = list[j];
                list[j] = list[j-1];
                list[j-1] = temp; 
            }
        }
    }

    unsigned long int sum=0;
    int r_count = 0;
    for(i=0; i<128; i++){
        sum += list[i].times;
    }
    for(i=0; i<128; i++){
        list[i].fre = list[i].times/(double)sum*100;
    }
    for(i=0; i<128; i++){
        if(list[i].times!=0)
            r_count++;
    }

    struct single_char NA, *min_0, *min_1;
    NA.fre=100;
    if(r_count == 0){
        printf("No content detected.\n");
        return 2;
    }
    if(r_count == 1){
        list[0].pos = 0;
    }
    for(i=0; i<r_count-1; i++){
        min_0 = &NA; min_1 = &NA;
        for(j=0; j<r_count+i; j++){
            if((list[j].fre <= (*min_0).fre) && (list[j].pos == -1)){
                min_0 = &list[j];
            }
        }
        (*min_0).pos = 0;
        (*min_0).parent = r_count+i;
        for(j=0; j<r_count+i; j++){
            if((list[j].fre <= (*min_1).fre) && (list[j].pos == -1)){
                min_1 = &list[j];
            }
        }
        (*min_1).pos = 1;
        (*min_1).parent = r_count+i;
        list[i+r_count].fre = (*min_0).fre + (*min_1).fre;
    }

    for(i=0; i<r_count; i++){
        cody(i);
    }
    for(i=0; i<r_count; i++){
        reverse(list[i].code);
    }


    FILE *wp = fopen("D:\\Code\\Jepress\\sample\\write.jprs", "wb");    //Make up the dictionary
    if(wp == NULL){
        printf("Unable to open the file!\n");
        return 1;
    }

    //I just stopped here to come up with a certain way to make the dictionary.
    int count=0, num=0;
    unsigned char byte=0;
    char *ch;
    while(input[num][0] != '\0'){
        ch = input[num];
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
        num++;
    }
    
    if(count != 0){
        byte = (byte << (8-count));
        fwrite(&byte, sizeof(unsigned char), 1, wp);
    }
    fclose(wp); 

    return;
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
    unsigned pow=64;
    for(int i=1; i<8; i++){
        if(a>=pow){
            c_char[i]='1';
            a -= pow;
        }
        else{
            c_char[i]='0';
        }
        pow /= 2;
    }
    strcpy(s_temp, c_char);
    return s_temp;
}
char *c_int(unsigned int a){
    char c_int[9]={0};
    unsigned int pow=128;
    for(int i=0; i<8; i++){
        if(a>=pow){
            c_int[i]='1';
            a -= pow;
        }
        else{
            c_int[i]='0';
        }
        pow /= 2;
    }
    strcpy(s_temp, c_int);
    return s_temp;
}
