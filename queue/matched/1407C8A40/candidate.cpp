#include <memory>
#include <emmintrin.h>
// non-original: explicit unaligned8-byte vector transfer follows native MOVSD bit-copy, with no floating arithmetic.
struct String_1400357E0{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
struct View_1400F2880{const char*pText;unsigned long long nLength;};
String_1400357E0* sub_00000001400F2880(String_1400357E0*,const View_1400F2880*); // 0x00000001400F2880
struct String_1401F2B60;
struct StringView_1401F2B60;
String_1401F2B60* sub_00000001401F2B60(String_1401F2B60* pString, const StringView_1401F2B60* pSource);   // 0x00000001401F2B60
struct Element_140696320;
void sub_0000000140696320(Element_140696320*,Element_140696320*); // 0x0000000140696320
struct Record{String_1400357E0 text;char gap28[0x90];char second[0x58];double value;int one,two;bool flag;Record(const Record& o){sub_00000001400F2880(&text,reinterpret_cast<const View_1400F2880*>(&o.text));sub_00000001401F2B60((String_1401F2B60*)second, (const StringView_1401F2B60*)o.second);_mm_store_sd(&value,_mm_load_sd(&o.value));one=o.one;two=o.two;flag=o.flag;}};
// Inferred actual128h-byte element construction with opaque second buffer constructor and scalar tail. Source begins with string view.
// 0x00000001407C8A40
void sub_00000001407C8A40(void*,const Record*first,const Record*last,Record*out){out=std::uninitialized_copy(first,last,out);sub_0000000140696320(reinterpret_cast<Element_140696320*>(out),reinterpret_cast<Element_140696320*>(out));}


