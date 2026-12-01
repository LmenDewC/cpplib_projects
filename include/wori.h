#ifndef WORI_H
#define WORI_H
#include<type_shit>
#include<adclib.h>

#define newL ass_out("\n",1)
#define clr ass_out("\033[2J\033[H",11)

inline long ass_in(char* buf,unsigned long len);
inline void ass_out(const char* buf,unsigned long len);

template<typename T>
inline void wrout(const T& input){
    using U=ts::decay_t<T>;
    static_assert(!ts::is_nullptr<U>{},
    "\033[31mTrying to output a nullptr?...Nice try bro \033[32m-kai(the author)\033[0m");
    if constexpr(ts::is_conv<T,const char*>{}){
        const char* text=input;
        long length=0;
        while(text[length]!='\0'){
            length++;
        }
        ass_out(text,length);
    }else
    if constexpr(ts::is_arithmetic<U>{}){
        long length;
        char buffer[128];
        if constexpr(ts::is_same<U,bool>{}){
            length=bool_char(input,buffer);
        }else
        if constexpr(ts::is_floating_pnt<U>{}){
            length=float_char(input,buffer,5);
        }else
        if constexpr(ts::is_same<U,char>{}){
            length=1;
            buffer[0]=input;
        }else{
            length=int_char(input,buffer);
        }
        ass_out(buffer,length);
    }
}

template<typename T, typename... Args>
inline void wrout(const T& input, const Args&... rest){
    wrout(input);
    wrout(rest...);
}

template<typename C>
inline C rin(){
    using U=ts::decay_t<C>;
    C resultA;
    U resultB;
    static char buffer[4096];
    int count=0;
    while(count<sizeof(buffer)-1){
        char c;
        long byte=ass_in(&c,1);
        if(byte<=0||c=='\n'){
            buffer[count]='\0';
            break;
        }
        buffer[count++]=c;
    }
    if constexpr(ts::is_arithmetic<U>{}){
        if constexpr(ts::is_same<U,bool>{}){
            char_bool(buffer,&resultB);
            return resultB;
        }else
        if constexpr(ts::is_floating_pnt<U>{}){
            char_float(buffer,&resultB);
            return resultB;
        }else
        if constexpr(ts::is_same<U,char>{}){
            return buffer[0];
        }else{
            char_int(buffer,&resultB);
            return resultB;
        }
    }else
    if constexpr(ts::is_conv<C,const char*>{}){
        const char* text=buffer;
        return text;
    }
    return resultA;
}

inline long ass_in(char* buf, unsigned long len) {
    long result;

    asm volatile(
        "syscall"
        : "=a"(result)
        : "0"(0L),       // syscall number: read
          "D"(0L),       // stdin
          "S"(buf),      // buffer
          "d"(len)       // length
        : "rcx", "r11", "memory"
    );

    return result;
}

inline void ass_out(const char* buf, unsigned long len) {
    asm volatile(
        "syscall"
        :
        : "a"(1L),       // syscall number: write
          "D"(1L),       // stdout
          "S"(buf),      // buffer
          "d"(len)       // length
        : "rcx", "r11", "memory"
    );
}
#endif