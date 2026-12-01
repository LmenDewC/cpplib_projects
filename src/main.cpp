#include<wori.h>



int main(){
    char input[256];
    long byte=read(INPUT,input,256);
    write(OUTPUT,input,byte);
    return 0;
}