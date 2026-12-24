#include <cstring>
#include <cstdlib>
// Non-original explicit registration inside the one-time initializer retains the real existing destructor address, rather than inventing its body.
struct String_1400357E0{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CDB0(String_1400357E0*,const char*,unsigned long long); // 0x000000014005CDB0
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void sub_00000001402DB2A0(); // 0x00000001402DB2A0
void sub_0000000141524FC0(); // 0x0000000141524FC0
extern unsigned long long g_0000000141E9E458; // 0x0000000141E9E458
struct Initializer{Initializer(){sub_00000001402DB2A0();atexit(sub_0000000141524FC0);}};struct Callable{virtual void Slot0();virtual bool Invoke(String_1400357E0*);};struct Input{const char* text;};
// Non-original tag-prefix member accessor, without asserting any inline callable capacity.
struct Slot{unsigned long long tag;Callable* Get(){auto value=tag;auto masked=value&~1ULL;return value&1?(Callable*)masked:(Callable*)this;}};
// 0x00000001402DC700
bool sub_00000001402DC700(Input* input){auto text=input->text;unsigned long long length;if(*text)length=strlen(text);else length=0;String_1400357E0 string;sub_000000014005CDB0(&string,text,length);static Initializer init;auto callable=((Slot*)&g_0000000141E9E458)->Get();bool result=callable->Invoke(&string);if(!(string.nCapacity&0x8000000000000000ULL)){auto data=string.pData;auto allocator=sub_0000000140B3AC60();allocator->Free(data);}return result;}


