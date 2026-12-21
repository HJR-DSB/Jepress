#include<stdio.h>
#include<string.h>
#include<math.h>

struct single_char{
        char chr;
        unsigned long int times;
        double fre;
        int pos, parent;
        char code[128];
    } list[256], temp;

void cody(int x);
void reverse(char *a);

int main(int argc, char *argv[]){
    int i, j, ch;

    for(i=0; i<256; i++){
        list[i].chr = i;
        list[i].times = 0;
        list[i].parent = (list[i].pos = -1);
        list[i].code[0] = '*';
    }

    FILE *fp = fopen(argv[1], "r");                     //Read the file.
    if(fp == NULL){
        printf("Failed to open the file!\n");
        return 1;
    }
    while((ch = fgetc(fp)) != EOF){
        list[ch].times++;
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
    int count = 0;
    for(i=0; i<128; i++){
        sum += list[i].times;
    }
    for(i=0; i<128; i++){
        list[i].fre = list[i].times/(double)sum;
    }
    for(i=0; i<128; i++){
        if(list[i].times!=0)
            count++;
    }

    struct single_char NA, *min_0, *min_1;
    NA.fre=1.0;
    if(count == 0){
        printf("No content detected.\n");
        return 2;
    }
    if(count == 1){
        list[0].pos = 0;
    }
    for(i=0; i<count-1; i++){
        min_0 = &NA; min_1 = &NA;
        for(j=0; j<count+i; j++){
            if((list[j].fre <= (*min_0).fre) && (list[j].pos == -1)){
                min_0 = &list[j];
            }
        }
        (*min_0).pos = 0;
        (*min_0).parent = count+i;
        for(j=0; j<count+i; j++){
            if((list[j].fre <= (*min_1).fre) && (list[j].pos == -1)){
                min_1 = &list[j];
            }
        }
        (*min_1).pos = 1;
        (*min_1).parent = count+i;
        list[i+count].fre = (*min_0).fre + (*min_1).fre;
    }

    double avebit=0, snentropy=0;
    for(i=0; i<count; i++){
        cody(i);
        reverse(list[i].code);
        avebit += strlen(list[i].code)*list[i].fre;
        snentropy += -list[i].fre*log2(list[i].fre);
    }

    printf("count=%d\n", count);
    for(i=0; i<count; i++){
        if(list[i].chr == 9){
            printf("\\t:\t%s\n", list[i].code);
        }
        else if(list[i].chr == 10){
            printf("\\n:\t%s\n", list[i].code);
        }
        else if(list[i].chr == 13){
            printf("\\r:\t%s\n", list[i].code);
        }
        else if(list[i].chr == 32){
            printf("(space):%s\n", list[i].code);
        }
        else{
            printf("%c:\t%s\n", list[i].chr, list[i].code);
        }
    }
    printf("Averange bits: %.2f\n", avebit);
    printf("Compress ratio: %.2f\n", avebit/8);
    printf("Shannon entropy: %.2f\n", snentropy);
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