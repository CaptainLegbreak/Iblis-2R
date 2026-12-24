#include <memory>
#include <emmintrin.h>
// non-original: explicit unaligned8-byte vector transfer follows native MOVSD bit-copy, with no floating arithmetic.
struct String_1400357E0{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
struct String_14025D300
{
    String_14025D300(String_14025D300&& tOther);   // 0x000000014025D300
};
struct Inner_1404B0A80
{
    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};
struct Element_140696320;
void sub_0000000140696320(Element_140696320*,Element_140696320*); // 0x0000000140696320
struct Record{String_1400357E0 text;char gap28[0x90];char second[0x58];double value;int one,two;bool flag;Record(const Record& o){((String_14025D300*)(&text))->String_14025D300::String_14025D300((String_14025D300&&)o.text);((Inner_1404B0A80*)second)->Inner_1404B0A80::Inner_1404B0A80((Inner_1404B0A80&&)o.second);_mm_store_sd(&value,_mm_load_sd(&o.value));one=o.one;two=o.two;flag=o.flag;}};
// Inferred 0x128-byte element construction with opaque second buffer constructor and scalar tail. Source begins with string view.
// 0x00000001407C8AF0
Record* sub_00000001407C8AF0(void*,const Record*first,const Record*last,Record*out){out=std::uninitialized_copy(first,last,out);sub_0000000140696320(reinterpret_cast<Element_140696320*>(out),reinterpret_cast<Element_140696320*>(out));return out;}
