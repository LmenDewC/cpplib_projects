#ifndef CSYS_H
#define CSYS_H

#define INPUT 0
#define OUTPUT 1


long read(long fd,char* buf, unsigned long size){
    register long rax asm("rax")=0;
    register long rdi asm("rdi")=fd;
    register const char* rsi asm("rsi")=buf;
    register unsigned long rdx asm("rdx")=size;
    asm volatile(
        "syscall\n"
        :"+a"(rax)
        :"D"(rdi),"S"(rsi),"d"(rdx)
        :"memory"
    );
    return rax;
}
long write(long fd,const char* buf,unsigned long size){
    register long rax asm("rax")=1;
    register long rdi asm("rdi")=fd;
    register const char* rsi asm("rsi")=buf;
    register unsigned long rdx asm("rdx")=size;
    asm volatile(
        "syscall\n"
        :"+a"(rax)
        :"D"(rdi),"S"(rsi),"d"(rdx)
        :"memory"
    );
    return rax;
}
#endif