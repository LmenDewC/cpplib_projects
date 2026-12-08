#include<dttool.h>

int main(){
    char buf[256];
    long byte=read(INPUT,buf,256);
    wrout(buf[4]);
    return 0;
}