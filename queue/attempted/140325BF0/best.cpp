#include <cstring>
#include <cstdlib>
// Non-original explicit registration inside the one-time initializer retains the real existing destructor address, rather than inventing its body.
struct String_140035890{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void sub_0000000140324790(); // 0x0000000140324790
void sub_00000001415B3740(); // 0x00000001415B3740
extern unsigned long long g_0000000141F8D868; // 0x0000000141F8D868
struct Initializer{Initializer(){sub_0000000140324790();atexit(sub_00000001415B3740);}};struct Callable{virtual void Slot0();virtual bool Invoke(String_140035890*);};struct Input{const char* text;};
// Non-original tag-prefix member accessor, without asserting any inline callable capacity.
struct Slot{unsigned long long tag;Callable* Get(){auto value=tag;auto masked=value&~1ULL;return value&1?(Callable*)masked:(Callable*)this;}};
// 0x0000000140325BF0
bool sub_0000000140325BF0(Input* input){auto text=input->text;unsigned long long length;if(*text)length=strlen(text);else length=0;String_140035890 string;sub_000000014005CDA0(&string,text,length);static Initializer init;auto callable=((Slot*)&g_0000000141F8D868)->Get();bool result=callable->Invoke(&string);if(!(string.nCapacity&0x8000000000000000ULL)){auto data=string.pData;auto allocator=sub_0000000140BB4BD0();allocator->Free(data);}return result;}


