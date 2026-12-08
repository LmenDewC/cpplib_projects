#ifndef CSYS_H
#define CSYS_H

//FILE DESCRIPTORS
#define INPUT 0
#define OUTPUT 1
/********************/
#define AT_FDCWD -100
//FLAGS
//ACCESS MODES
#define O_RDONLY 00000000
#define O_WRONLY 00000001
#define O_RDWR 00000002
#define O_ACCMODE 00000003
//CREATION
#define O_CREAT 00000100
#define O_EXCL 00000200
#define O_NOCTTY 00000400
#define O_TRUNC 00001000
#define O_TMPFILE 020200000
//FILE BEHAVIOR
#define O_APPEND 00002000
#define O_NONBLOCK 00004000
#define O_NDELAY O_NONBLOCK
#define O_DSYNC 00010000
#define O_ASYNC 00020000
#define O_DIRECT 00040000
#define O_LARGEFILE 00100000
//PATH BEHAVIOR
#define O_DIRECTORY 00200000
#define O_NOFOLLOW 00400000
#define O_NOATIME 01000000
#define O_CLOEXEC 02000000
#define O_PATH 010000000
//SYNCHRONIZATION
#define O_SYNC 04010000
#define O_RSYNC O_SYNC

//MODES
//SPECIAL
#define S_ISUID 04000 //set-user-id
#define S_ISGID 02000 //set-group-id
#define S_ISVTX 01000 //sticky bit
//OWNER
#define S_IRUSR 0400 //owner read
#define S_IWUSR 0200 //write
#define S_IXUSR 0100 //execute
#define S_IRWXU 0700 //read, write, execute
//GROUP
#define S_IRGRP 0040
#define S_IWGRP 0020
#define S_IXGRP 0010 
#define S_IRWXG 0070
//OTHERS
#define S_IROTH 0004
#define S_IWOTH 0002
#define S_IXOTH 0001
#define S_IRWXO 0007

// FD FLAGS
#define FD_CLOEXEC      00000001

// FCNTL COMMANDS
#define F_DUPFD         0
#define F_GETFD         1
#define F_SETFD         2
#define F_GETFL         3
#define F_SETFL         4
#define F_GETLK         5
#define F_SETLK         6
#define F_SETLKW        7
#define F_SETOWN        8
#define F_GETOWN        9
#define F_SETSIG        10
#define F_GETSIG        11
#define F_SETOWN_EX     15
#define F_GETOWN_EX     16
#define F_GETOWNER_UIDS 17

// OPEN FILE DESCRIPTION LOCKING
#define F_OFD_GETLK     36
#define F_OFD_SETLK     37
#define F_OFD_SETLKW    38

// LOCK TYPES
#define F_RDLCK         0
#define F_WRLCK         1
#define F_UNLCK         2

// BSD LOCKING
#define LOCK_SH         1
#define LOCK_EX         2
#define LOCK_NB         4
#define LOCK_UN         8
#define LOCK_MAND       32
#define LOCK_READ       64
#define LOCK_WRITE      128
#define LOCK_RW         192

// FILE OWNER TYPES
#define F_OWNER_TID     0
#define F_OWNER_PID     1
#define F_OWNER_PGRP    2

// OTHER FLAGS
#define F_LINUX_SPECIFIC_BASE 1024
#define F_EXLCK         4
#define F_SHLCK         8

// SEEK ORIGIN
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

long open(const char* path,unsigned long flags,int modes){
    register long x0 asm("x0")=AT_FDCWD;
    register const char* x1 asm("x1")=path;
    register unsigned long x2 asm("x2")=flags;
    register int x3 asm("x3")=modes;
    register int x8 asm("x8")=56;
    asm volatile(
        "svc #0\n"
        :"+r"(x0)
        :"r"(x1),"r"(x2),"r"(x3),"r"(x8)
        :"memory"
        );
    return x0;
}
long openat(int dfd,const char* path,unsigned long flags,int modes){
    register long x0 asm("x0")=dfd;
    register const char* x1 asm("x1")=path;
    register unsigned long x2 asm("x2")=flags;
    register int x3 asm("x3")=modes;
    register int x8 asm("x8")=56;
    asm volatile(
        "svc #0\n"
        :"+r"(x0)
        :"r"(x1),"r"(x2),"r"(x3),"r"(x8)
        :"memory"
        );
    return x0;
}
long close(int fd){
    register long x0 asm("x0")=fd;
    register int x8 asm("x8")=57;
    asm volatile(
        "svc #0\n"
        :"+r"(x0)
        :"r"(x8)
        :"memory"
    );
    return x0;
}

<<<<<<< HEAD
=======
//fd
#define INPUT 0
#define OUTPUT 1

>>>>>>> d565e20 (hehe)
long write(long fd,const char* buf,unsigned long size){
    register long x0 asm("x0")=fd;
    register const char* x1 asm("x1")=buf;
    register unsigned long x2 asm("x2")=size;
    register int x8 asm("x8")=64;
    asm volatile(
        "svc #0\n"
        :"+r"(x0)
        :"r"(x1),"r"(x2),"r"(x8)
        :"memory"
    );
    return x0;
}

long read(long fd,char* buf, unsigned long size){
    register long x0 asm("x0")=fd;
    register const char* x1 asm("x1")=buf;
    register unsigned long x2 asm("x2")=size;
    register int x8 asm("x8")=63;
    asm volatile(
        "svc #0\n"
        :"+r"(x0)
        :"r"(x1),"r"(x2),"r"(x8)
        :"memory"
    );
<<<<<<< HEAD
<<<<<<< HEAD
    /*
     *	when using read function, 2 additional bytes are added
     *	first accidental additional byte is a '\n'
     *	second accidental additional byte is still a mystery
     *	it shows a null terminator though read doesnt automatically
     *	adds a null terminator
     */
    if(fd==INPUT)x0-=2;
=======
    if(buf[x0]=='\n'||buf[x0]=='\0')x0-=1;
>>>>>>> d565e20 (hehe)
=======
>>>>>>> 5c2e566 (added dray, and init_list)
    return x0;
}

inline void execve(const char* buf){
    char arg[100];
    int count=0;
    while(buf[count+5]!='\0'&&count<99){
        arg[count]=buf[count+5];
        count++;
    }
    arg[count]='\0';
    count=0;
    char cmd[100];
    while(buf[count]!=' '&&count<99){
        cmd[count]=buf[count];
        count++;
    }
    cmd[count]='\0';
    count=0;
    char path[100]="/bin/";
    while(cmd[count]!='\0'){
        path[count+5]=cmd[count];
        count++;
    }
    path[count+5]='\0';
    count=0;
    
    const char* argv[]={path,arg,nullptr};
    const char* envp[]={"PATH=/bin:/usr/bin",nullptr};
    asm volatile(
        "mov x0,%0\n\t"
        "mov x1,%1\n\t"
        "mov x2,%2\n\t"
        "mov x8,#221\n\t"
        "svc #0\n\t"
        :
        :"r"(path),"r"(argv),"r"(envp)
        :"x0","x1","x2","x8","memory"
    );
}

inline char* getcwd_(char* buf,unsigned long size){
    long ret;
    asm volatile(
        "mov x0,%1\n\t"
        "mov x1,%2\n\t"
        "mov x8,#17\n\t"
        "svc #0\n\t"
        :"=&r"(ret)
        :"r"(buf),"r"(size)
        :"x0","x1","x8","memory"
    );
    if(ret<0)return nullptr;
    return buf;
}
inline char* getcwd(){
    char buf[256];
    unsigned long size=sizeof(buf)/sizeof(buf[0]);
    char* ret=getcwd_(buf,size);
    return ret;
}

inline void chdir(const char* buf){
    asm volatile(
        "mov x0,%0\n\t"
        "mov x8,#49\n\t"
        "svc #0"
        :
        :"r"(buf)
        :"x0","x8","memory"
    );
}
<<<<<<< HEAD
#endif
=======

long fcntl(int fd, unsigned long cmd,unsigned long arg){
    register int x0 asm("x0")=fd;
    register unsigned long x1 asm("x1")=cmd;
    register unsigned long x2 asm("x2")=arg;
    register unsigned int x8 asm("x8")=25;
    asm volatile(
        "svc #0\n"
        :"+r"(fd)
        :"r"(x0),"r"(x1),"r"(x2),"r"(x8)
        :"memory"
    );
    return fd;
}

long lseek(long fd,long offset,unsigned long whence){
    register long x0 asm("x0")=fd;
    register long x1 asm("x1")=offset;
    register unsigned long x2 asm("x2")=whence;
    register long x8 asm("x8")=62;
    asm volatile(
        "svc #0\n"
        :"+r"(x0)
        :"r"(x1),"r"(x2),"r"(x8)
        :"memory"
    );
    return x0;
}

long ftruncate(long fd,long length){
    register long x0 asm("x0")=fd;
    register long x1 asm("x1")=length;
    register long x8 asm("x8")=46;
    asm volatile(
        "svc #0\n"
        :"+r"(x0)
        :"r"(x1),"r"(x8)
        :"memory"
    );
    return x0;
}

#endif
>>>>>>> 5c2e566 (added dray, and init_list)
