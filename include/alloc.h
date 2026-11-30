#ifndef ALLOC_H
#define ALLOC_H
static char heap[1<<20];
static unsigned long heap_pos=0;

void* operator new(unsigned long n){
    n=(n+15)&~15UL;              // keep 16-byte alignment
    void* p=&heap[heap_pos];
    heap_pos+=n;
    return p;
}
void* operator new[](unsigned long n){ return operator new(n); }
void operator delete(void*) noexcept {}
void operator delete[](void*) noexcept {}
void operator delete(void*,unsigned long) noexcept {}
void operator delete[](void*,unsigned long) noexcept {}
#endif