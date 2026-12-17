#include <string.h>
#include <emmintrin.h>
using U64=unsigned long long;
static inline __m128i ZeroGroup(){__m128i value;memset(&value,0,sizeof value);return value;}
struct StringView_1408B4D50{const char*szData;U64 nLength;};
struct TypeInfo_1408B4D50{unsigned nIndex,nId;StringView_1408B4D50 tName;};
TypeInfo_1408B4D50 sub_00000001408B4D50(); // 0x00000001408B4D50
int sub_0000000140087430(); // 0x0000000140087430
struct Token_889400;Token_889400*sub_0000000140889400();
#pragma pack(push,4)
struct Options_889400{unsigned count;U64 flags;unsigned short tail;};
#pragma pack(pop)
// non-original: labelled physical hidden-result ABI view initializes the actual24B TypeInfo member directly; canonical value-return declaration remains unchanged.
// non-original explicit metadata/value views. Packed4 option block reproduces actual unaligned flags3C; ordinary alignment explains untouched padding. No original metadata type identity asserted.
struct Token_889400{TypeInfo_1408B4D50 type;unsigned count;__m128i group20;U64 elementSize;Options_889400 options;U64 zero48;int(*empty)();Token_889400*(*getter58)();Token_889400*(*getter60)();U64 zero68;__m128i group70,group80;U64 zero90;
Token_889400(Token_889400*(*getter)()){using PhysicalTypeInfo=TypeInfo_1408B4D50*(*)(TypeInfo_1408B4D50*);reinterpret_cast<PhysicalTypeInfo>(sub_00000001408B4D50)(&type);empty=sub_0000000140087430;count=0;group20=_mm_setzero_si128();elementSize=0x24;options.count=0;options.flags=0x10000;options.tail=0;zero48=0;getter58=getter;getter60=getter;zero68=0;group80=ZeroGroup();group70=_mm_setzero_si128();zero90=0;}};
// 0x0000000140889400
Token_889400*sub_0000000140889400(){static Token_889400 token(sub_0000000140889400);return &token;}
