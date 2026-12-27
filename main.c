#include<stdio.h>
struct column
{
    char row[4];
};

int main(){
    char lane[3];
    struct column c1;
    for(int j=0;j<4;j++){
        c1.row[j] = '|';
    }
for(int i=0;i<15;i++){
    for(int j=0;j<4;j++){
        printf("%c\t",c1.row[j]);
    }
    printf("\n");
}
    return 0;
}