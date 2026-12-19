#include<stdio.h>

struct single_char{
        char chr;
        unsigned int times;
        double fre;
    } list[1028], temp;

int main(int argc, char *argv[]){
    int i, j, ch, sum=0, count=0;
    for(i=0; i<128; i++){
        list[i].chr = i;
        list[i].times = 0;
    }
    FILE *fp = fopen(argv[1], "r");
    if(fp == NULL){
        printf("Failed to open the file!\n");
        return 1;
    }
    while((ch = fgetc(fp)) != EOF){
        list[ch].times++;
    }
    fclose(fp);
    for(i=0; i<128; i++){
        for(j=1; j<128-i; j++){
            if(list[j].times>list[j-1].times){
                temp = list[j];
                list[j] = list[j-1];
                list[j-1] = temp; 
            }
        }
    }
    for(i=0; i<128; i++){
        sum += list[i].times;
    }
    for(i=0; i<128; i++){
        list[i].fre = list[i].times/(double)sum*100;
    }
    printf("Char\tTimes\tFrequency\n");
    printf("(tolal)\t%d\t100%%\n", sum);
    i=0;
    while(i<128){
        if(list[i].times!=0){
            count++;
            if(list[i].chr == 9){
                printf("\\t\t%d\t%.2f%%\n", list[i].times, list[i].fre);
            }
            else if(list[i].chr == 10){
                printf("\\n\t%d\t%.2f%%\n", list[i].times, list[i].fre);
            }
            else if(list[i].chr == 13){
                printf("\\r\t%d\t%.2f%%\n", list[i].times, list[i].fre);
            }
            else if(list[i].chr == 32){
                printf("(space)\t%d\t%.2f%%\n", list[i].times, list[i].fre);
            }
            else{
                printf("%c\t%d\t%.2f%%\n", list[i].chr, list[i].times, list[i].fre);
            }
        }
        i++;
    }
    return 0;
}

