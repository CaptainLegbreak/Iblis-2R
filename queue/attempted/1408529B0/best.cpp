#include <string.h>
#include <new>
struct Allocator_1408529B0{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned long long);};
extern void** g_0000000141D0B5C0; // 0x0000000141D0B5C0
struct String_1408529B0 {char* pText;unsigned long long nLength,nCapacity;char a[160];String_1408529B0(){memset(&nLength,0,176);} void Initialize(){nLength=0;pText=a;nCapacity=0x800000000000009aull;pText[0]=0;} };
struct Object_1408529B0 {int n0;unsigned char b4;char pad5[3];unsigned long long n8,n10,n18;int n20;unsigned char b24;char pad25[3];unsigned long long n28,n30;String_1408529B0 t38;unsigned long long nF0,nF8;Object_1408529B0():pad5{},pad25{}{n0=0;b4=4;n8=0;n10=0;n18=0;n20=0;b24=0;n28=0;n30=0;t38.Initialize();nF0=0;nF8=0;} };
// 0x00000001408529B0
Object_1408529B0* sub_00000001408529B0(){return new(((Allocator_1408529B0*)&g_0000000141D0B5C0)->Alloc(256,8)) Object_1408529B0;}


// iblis: std:c++17
