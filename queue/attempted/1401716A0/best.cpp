#include <string.h>
struct String_140035890;
void sub_000000014005CEC0(String_140035890*,unsigned long long); // 0x000000014005CEC0
// Non-original large inline storage view; the observed limit31 requires32 byte storage includingNUL.
struct LargeString_1401716A0 {char* data;unsigned long long size,capacity;char storage[32];};
// Initializes an inline string and copies a terminated source into its expanded local storage.
// 0x00000001401716A0
LargeString_1401716A0* sub_00000001401716A0(LargeString_1401716A0* p,const char* text){unsigned long long length=0;p->size=length;p->data=p->storage;p->capacity=0x800000000000000full;p->data[0]=0;if(*text){length=~0ull;do{++length;}while(text[length]);p->capacity |= 31;sub_000000014005CEC0(reinterpret_cast<String_140035890*>(p),length);if(length)memcpy(p->data,text,length);}else{p->capacity |= 31;sub_000000014005CEC0(reinterpret_cast<String_140035890*>(p),0);}p->data[length]=0;p->size=length;return p;}


