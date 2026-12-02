#include<wori.h>
#include<csys.h>
#include<cstr.h>

int main(){
    long byte;
    char buf[256];
    cstr file=rin<cstr>();
    int fd=open(file,O_RDONLY,S_IRWXG|S_IRWXO|S_IRWXU);
    if(fd<0){
        wrout("File does not exist\n");
        wrout("Create file?[y/n]:");
        char yn=rin<char>();
        if(yn=='n'||yn=='N')return 0;
        int fd=open(file,O_RDWR|O_CREAT,S_IRWXG|S_IRWXO|S_IRWXU);
        byte=read(INPUT,buf,256);
        write(fd,buf,byte);
        return 0;
    }
    byte=read(fd,buf,256);
    write(OUTPUT,buf,byte);
    close(fd);
    return 0;
}