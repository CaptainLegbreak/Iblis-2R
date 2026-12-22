#include <memory>
#include <emmintrin.h>
// non-original: explicit unaligned8-byte vector transfer follows native MOVSD bit-copy, with no floating arithmetic.
struct String_140035890{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
struct String_1402A5050
{
    String_1402A5050(String_1402A5050&& tOther);   // 0x00000001402A5050
};
struct Inner_14051EDB0
{
    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};
struct Element_140705F70;
void sub_0000000140705F70(Element_140705F70*,Element_140705F70*); // 0x0000000140705F70
struct Record{String_140035890 text;char gap28[0x90];char second[0x58];double value;int one,two;bool flag;Record(const Record& o){((String_1402A5050*)(&text))->String_1402A5050::String_1402A5050((String_1402A5050&&)o.text);((Inner_14051EDB0*)second)->Inner_14051EDB0::Inner_14051EDB0((Inner_14051EDB0&&)o.second);_mm_store_sd(&value,_mm_load_sd(&o.value));one=o.one;two=o.two;flag=o.flag;}};
// Inferred 0x128-byte element construction with opaque second buffer constructor and scalar tail. Source begins with string view.
// 0x0000000140839CB0
Record* sub_0000000140839CB0(void*,const Record*first,const Record*last,Record*out){out=std::uninitialized_copy(first,last,out);sub_0000000140705F70(reinterpret_cast<Element_140705F70*>(out),reinterpret_cast<Element_140705F70*>(out));return out;}
