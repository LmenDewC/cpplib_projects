<<<<<<< HEAD
#include<wori.h>
#include<csys.h>
<<<<<<< HEAD
#include<cstr.h>

int main(int argc,char** argv){
    if(argc!=2){
        wrout("Input filename at argument_2");
        return 1;
    }
    cstr file=argv[1];
    int fd=open(file,O_RDWR|O_CREAT|O_APPEND,S_IRWXG);
    if(fd<0){
        wrout("Failed to open file",file);
        return 1;
    }

    long byte;
    char buf[256];

    byte=read(fd,buf,256);
    if(byte!=0){
        write(WRITE,buf,byte);
    }
    /*
    while(true){
        byte=read(READ,buf,256);

    }
    */

    close(fd);
=======
#include<dttool.h>

int main(){
    char buf[256];
    long byte=read(INPUT,buf,256);
    wrout(buf[4]);
>>>>>>> d565e20 (hehe)
    return 0;
}
=======

>>>>>>> 5c2e566 (added dray, and init_list)
