#include <string.h>
struct String_140035890;
void sub_000000014005CEC0(String_140035890*,unsigned long long); // 0x000000014005CEC0
// Non-original large inline storage view; the observed limit47 requires48 byte storage includingNUL.
struct LargeString_1400AD430 {char* data;unsigned long long size,capacity;char storage[48];};
// Initializes an inline string and copies a terminated source into its expanded local storage.
// 0x00000001400AD430
LargeString_1400AD430* sub_00000001400AD430(LargeString_1400AD430* p,const char* text){unsigned long long length=0;p->size=length;p->data=p->storage;p->capacity=0x800000000000000full;p->data[0]=0;if(*text){length=strlen(text);p->capacity |= 47;sub_000000014005CEC0(reinterpret_cast<String_140035890*>(p),length);if(length)memcpy(p->data,text,length);}else{p->capacity |= 47;sub_000000014005CEC0(reinterpret_cast<String_140035890*>(p),0);}p->data[length]=0;p->size=length;return p;}




