#ifndef CSYS_H
#define CSYS_H
//FILE DESCRIPTOR
#define INPUT 0
#define OUTPUT 1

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

inline long read(long fd,char* buf, unsigned long size){
    long result;
    asm volatile(
        "syscall\n"
        :"=a"(result)
        :"0"(0L),"D"(fd),"S"(buf),"d"(size)
        :"rcx","r11","memory"
    );
    return result;
}
inline long write(long fd,const char* buf,unsigned long size){
    long result;
    asm volatile(
        "syscall\n"
        :"=a"(result)
        :"0"(1L),"D"(fd),"S"(buf),"d"(size)
        :"rcx","r11","memory"
    );
    return result;
}

inline long open(const char* filename,int flags,long modes){
    long result;
    asm volatile(
        "syscall\n"
        :"=a"(result)
        :"0"(2L),"D"(filename),"S"(flags),"d"(modes)
        :"rcx","r11","memory"
    );
    return result;
}

inline long close(int fd){
    long result;
    asm volatile(
        "syscall\n"
        :"=a"(result)
        :"0"(3L),"D"(fd)
        :"rcx","r11","memory"
    );
    return result;
}

struct stat {
    unsigned long st_dev;
    unsigned long st_ino;
    unsigned long st_nlink;
    unsigned int  st_mode;
    unsigned int  st_uid;
    unsigned int  st_gid;
    unsigned int  pad0;
    unsigned long st_rdev;
    long          st_size;
    long          st_blksize;
    long          st_blocks;
    long          st_atime;
    unsigned long st_atime_nsec;
    long          st_mtime;
    unsigned long st_mtime_nsec;
    long          st_ctime;
    unsigned long st_ctime_nsec;
    long          reserved[3];
};
inline long stat(const char* filename, struct stat* statbuf){
    long result;
    asm volatile(
        "syscall\n"
        :"=a"(result)
        :"0"(4L),"D"(filename),"S"(statbuf)
        :"rcx","r11","memory"
    );
    return result;
}
inline long fstat(int fd,struct stat* statbuf){
    long result;
    asm volatile(
        "syscall\n"
        :"=a"(result)
        :"0"(5L),"D"(fd),"S"(statbuf)
        :"rcx","r11","memory"
    );
    return result;
}
inline long lstat(const char* filename, struct stat* statbuf){
    long result;
    asm volatile(
        "syscall\n"
        :"=a"(result)
        :"0"(6L),"D"(filename),"S"(statbuf)
        :"rcx","r11","memory"
    );
    return result;
}

long execve(const char* filename,const char* const* argv,const char* const* envp){
    long result;
    asm volatile(
        "syscall\n"
        :"=a"(result)
        :"a"(59L),"D"(filename),"S"(argv),"d"(envp)
        :"rcx","r11","memory"
    );
    return result;
}


long getcwd(char* buf,unsigned long size){
    long result;
    asm volatile(
        "syscall\n"
        :"=a"(result)
        :"a"(79L),"D"(buf),"S"(size)
        :"rcx","r11","memory"
    );
    return result;
}
long chdir(const char* buf){
    long result;
    asm volatile(
        "syscall\n"
        :"=a"(result)
        :"a"(80L),"D"(buf)
        :"rcx","r11","memory"
    );
    return result;
}
long fchdir(int fd){
    long result;
    asm volatile(
        "syscall\n"
        :"=a"(result)
        :"a"(81L),"D"(fd)
        :"rcx","r11","memory"
    );
    return result;
}
#endif