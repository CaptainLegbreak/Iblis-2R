#include <string.h>
#include <emmintrin.h>
using U64=unsigned long long;
int sub_00000001406F56E0(); // 0x00000001406F56E0
int sub_0000000140087430(); // 0x0000000140087430
struct Token_6E7B90;Token_6E7B90*sub_00000001406E7B90();
struct IDs_6E7B90{int first,second;};
struct Span_6E7B90{U64 first,second;Span_6E7B90():first(0),second(0){}Span_6E7B90&operator=(const Span_6E7B90&other){_mm_storeu_ps(reinterpret_cast<float*>(this),_mm_loadu_ps(reinterpret_cast<const float*>(&other)));return*this;}};
#pragma pack(push,4)
struct Options_6E7B90{unsigned count;U64 flags;unsigned short tail;};
#pragma pack(pop)
// non-original explicit metadata/value views. Packed4 option block reproduces actual unaligned flags3C; ordinary alignment explains untouched padding. No original metadata type identity asserted.
struct Token_6E7B90{int first,second;Span_6E7B90 span;unsigned count;__m128i group20;U64 elementSize;Options_6E7B90 options;U64 zero48;int(*empty)();Token_6E7B90*(*getter58)();Token_6E7B90*(*getter60)();U64 zero68;__m128i group70,group80;U64 zero90;
Token_6E7B90(IDs_6E7B90 ids,Token_6E7B90*(*getter)()){second=ids.second;Span_6E7B90 value;empty=sub_0000000140087430;first=ids.first;span=static_cast<const Span_6E7B90&>(value);count=0;group20=_mm_setzero_si128();memset(&group70,0,sizeof group70);elementSize=8;options.count=0;options.flags=0x10000;options.tail=0;zero48=0;getter58=getter;getter60=getter;zero68=0;group80=_mm_setzero_si128();zero90=0;}};
// 0x00000001406E7B90
Token_6E7B90*sub_00000001406E7B90(){static Token_6E7B90 token(IDs_6E7B90{sub_00000001406F56E0(),sub_00000001406F56E0()},sub_00000001406E7B90);return &token;}
