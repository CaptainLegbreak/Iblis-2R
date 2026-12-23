#include <memory>
#include <emmintrin.h>
// non-original: explicit unaligned8-byte vector transfer follows native MOVSD bit-copy, with no floating arithmetic.
struct String_140035890{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
struct View_140111C30{const char*pText;unsigned long long nLength;};
String_140035890* sub_0000000140111C30(String_140035890*,const View_140111C30*); // 0x0000000140111C30
struct String_140237810;
struct StringView_140237810;
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810
struct Element_140705F70;
void sub_0000000140705F70(Element_140705F70*,Element_140705F70*); // 0x0000000140705F70
struct Record{String_140035890 text;char gap28[0x90];char second[0x58];double value;int one,two;bool flag;Record(const Record& o){sub_0000000140111C30(&text,reinterpret_cast<const View_140111C30*>(&o.text));sub_0000000140237810((String_140237810*)second, (const StringView_140237810*)o.second);_mm_store_sd(&value,_mm_load_sd(&o.value));one=o.one;two=o.two;flag=o.flag;}};
// Inferred actual128h-byte element construction with opaque second buffer constructor and scalar tail. Source begins with string view.
// 0x0000000140839C00
void sub_0000000140839C00(void*,const Record*first,const Record*last,Record*out){out=std::uninitialized_copy(first,last,out);sub_0000000140705F70(reinterpret_cast<Element_140705F70*>(out),reinterpret_cast<Element_140705F70*>(out));}


