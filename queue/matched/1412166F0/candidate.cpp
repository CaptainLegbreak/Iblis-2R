#include <string.h>
extern const char g_0000000141702818[]; // 0x0000000141702818
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30; // 0x0000000141CFBD30
extern ProtoString_14132B2C0* g_0000000141D211E8; // 0x0000000141D211E8
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs the submitted real definition returns the empty-string pointer; this caller discards it.
struct Head_1412166F0{void* pRoot;Head_1412166F0* pLeft;Head_1412166F0* pRight;bool bFlag;unsigned long long nCount;Head_1412166F0():pRoot(nullptr),pLeft(this),pRight(this),bFlag(false),nCount(0){} };
struct Array_1412166F0{void* pBegin;void* pEnd;int nCount;Array_1412166F0():pBegin(nullptr),pEnd(nullptr),nCount(0){} };
#pragma pack(push,4)
struct Fields_1412166F0{unsigned long long n3C;unsigned int n44;};
#pragma pack(pop)
struct Object_1412166F0{const void* pVtbl;Head_1412166F0 head;void* p30;unsigned int n38;Fields_1412166F0 fields;Array_1412166F0 first,second;int n78,n7C;ProtoString_14132B2C0* p80;ProtoString_14132B2C0* p88;int n90;bool b94;Object_1412166F0();};
// 0x00000001412166F0
Object_1412166F0::Object_1412166F0():pVtbl(g_0000000141702818),p30(nullptr){::google::protobuf::internal::GetEmptyString();p80=g_0000000141CFBD30;p88=g_0000000141D211E8;fields.n3C=0;fields.n44=0;n78=0;n7C=1;n90=0;b94=true;memset(&n38,0,4);}

