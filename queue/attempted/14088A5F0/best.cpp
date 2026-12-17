#include <string.h>
#include <emmintrin.h>
using U64=unsigned long long;
int sub_00000001408B52E0(); // 0x00000001408B52E0
int sub_0000000140087430(); // 0x0000000140087430
struct Token_88A5F0;Token_88A5F0*sub_000000014088A5F0();
struct IDs_88A5F0{int first,second;};
struct Span_88A5F0{U64 first,second;Span_88A5F0():first(0),second(0){}Span_88A5F0&operator=(const Span_88A5F0&other){_mm_storeu_ps(reinterpret_cast<float*>(this),_mm_loadu_ps(reinterpret_cast<const float*>(&other)));return*this;}};
#pragma pack(push,4)
struct Options_88A5F0{unsigned count;U64 flags;unsigned short tail;};
#pragma pack(pop)
// non-original explicit metadata/value views. Packed4 option block reproduces actual unaligned flags3C; ordinary alignment explains untouched padding. No original metadata type identity asserted.
struct Token_88A5F0{int first,second;Span_88A5F0 span;unsigned count;__m128i group20;U64 elementSize;Options_88A5F0 options;U64 zero48;int(*empty)();Token_88A5F0*(*getter58)();Token_88A5F0*(*getter60)();U64 zero68;__m128i group70,group80;U64 zero90;
Token_88A5F0(IDs_88A5F0 ids,Token_88A5F0*(*getter)()){second=ids.second;Span_88A5F0 value;empty=sub_0000000140087430;first=ids.first;span=static_cast<const Span_88A5F0&>(value);count=0;group20=_mm_setzero_si128();memset(&group70,0,sizeof group70);elementSize=152;options.count=0;options.flags=0x10000;options.tail=0;zero48=0;getter58=getter;getter60=getter;zero68=0;group80=_mm_setzero_si128();zero90=0;}};
// 0x000000014088A5F0
Token_88A5F0*sub_000000014088A5F0(){static Token_88A5F0 token(IDs_88A5F0{sub_00000001408B52E0(),sub_00000001408B52E0()},sub_000000014088A5F0);return &token;}
