#ifndef DRAY_H
#define DRAY_H

#include<dttool.h>
#include<type_shit>
template<typename T>
struct dray{
private:
    T* data;
    unsigned int size;
public:
    template<typename... Args>
    dray(Args... buf){
        size=sizeof...(Args);
        data=new T[size];
        T temp[]={static_cast<T>(buf)...};
        for(int i=0;i<=size;i++){
            data[i]=temp[i];
        }
    }
    
    T value(){
        return *data;
    }
    ~dray(){
        delete[] data;
        size=0;
    }
};

#endif