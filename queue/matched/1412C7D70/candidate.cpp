#include <cctype>
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0*,const char*,unsigned long long); // 0x000000014005CDB0
struct String_1400357E0{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_1400357E0(const char*p,unsigned long long n){sub_000000014005CDB0(this,p,n);}~String_1400357E0(){if(!(nCapacity&0x8000000000000000ull)){auto p=pData;sub_0000000140B3AC60()->Free(p);}}};
struct Key{unsigned long long id;const char*text;unsigned long long length;};
String_1400357E0* sub_00000001410E3C90(void*,const Key*); // 0x00000001410E3C90
// Inferred map string append with a genuine temporary string and observed signed-char toupper promotion.
// 0x00000001412C7D70
void sub_00000001412C7D70(char*self,const Key*key){String_1400357E0 text(key->text,key->length);text.pData[0]=static_cast<char>(toupper(text.pData[0]));auto value=sub_00000001410E3C90(self+0xD0,key);((String_1400357E0*)value)->assign(text.pData, text.nSize);}

