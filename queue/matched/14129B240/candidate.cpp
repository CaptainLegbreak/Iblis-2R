#include <string.h>
extern const char g_00000001417EFE48[]; // 0x00000001417EFE48
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
extern ProtoString_1413B9650* g_0000000141E10408; // 0x0000000141E10408
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// iblis: differs the submitted real definition returns the empty-string pointer; this caller discards it.
struct Head_14129B240{void* pRoot;Head_14129B240* pLeft;Head_14129B240* pRight;bool bFlag;unsigned long long nCount;Head_14129B240():pRoot(nullptr),pLeft(this),pRight(this),bFlag(false),nCount(0){} };
struct Array_14129B240{void* pBegin;void* pEnd;int nCount;Array_14129B240():pBegin(nullptr),pEnd(nullptr),nCount(0){} };
#pragma pack(push,4)
struct Fields_14129B240{unsigned long long n3C;unsigned int n44;};
#pragma pack(pop)
struct Object_14129B240{const void* pVtbl;Head_14129B240 head;void* p30;unsigned int n38;Fields_14129B240 fields;Array_14129B240 first,second;int n78,n7C;ProtoString_1413B9650* p80;ProtoString_1413B9650* p88;int n90;bool b94;Object_14129B240();};
// 0x000000014129B240
Object_14129B240::Object_14129B240():pVtbl(g_00000001417EFE48),p30(nullptr){::google::protobuf::internal::GetEmptyString();p80=g_0000000141DEAF58;p88=g_0000000141E10408;fields.n3C=0;fields.n44=0;n78=0;n7C=1;n90=0;b94=true;memset(&n38,0,4);}

