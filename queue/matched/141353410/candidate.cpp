#include <cctype>
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
struct String_140035890{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_140035890(const char*p,unsigned long long n){sub_000000014005CDA0(this,p,n);}~String_140035890(){if(!(nCapacity&0x8000000000000000ull)){auto p=pData;sub_0000000140BB4BD0()->Free(p);}}};
struct Key{unsigned long long id;const char*text;unsigned long long length;};
String_140035890* sub_0000000141168140(void*,const Key*); // 0x0000000141168140
// Inferred map string append with a genuine temporary string and observed signed-char toupper promotion.
// 0x0000000141353410
void sub_0000000141353410(char*self,const Key*key){String_140035890 text(key->text,key->length);text.pData[0]=static_cast<char>(toupper(text.pData[0]));auto value=sub_0000000141168140(self+0xD0,key);((String_140035890*)value)->assign(text.pData, text.nSize);}

