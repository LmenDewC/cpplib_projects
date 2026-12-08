#include<adclib.h>
#include<wori.h>

int main(){
    const char* input=rin<const char*>();
    int output;
    int length=char_int(input,&output);
    wrout(output);newL;
    return 0;
}