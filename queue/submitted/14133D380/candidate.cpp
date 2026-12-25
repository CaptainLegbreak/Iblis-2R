#include <new>
// Non-original reconstructed message prefix, with the canonical engine string and proto-empty default fields.
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
static ProtoString_14132B2C0* g_0000000141CFBD30; // 0x0000000141CFBD30
extern const char g_00000001417198A0[]; // 0x00000001417198A0
struct String_1400357E0{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_1400357E0(){nSize=0;pData=aBuffer;nCapacity=0x800000000000000full;pData[0]=0;}};
struct Base_13CB7D0{const void* table;Base_13CB7D0(){table=g_00000001417198A0;}};
struct Message_13CB7D0:Base_13CB7D0{String_1400357E0 text;int a30[2];unsigned long long f38,f40;unsigned int f48;char pad4C[4];ProtoString_14132B2C0* f50;unsigned long long f58,f60,f68,f70;ProtoString_14132B2C0* f78;unsigned long long f80,f88,f90;unsigned int f98;char pad9C[4];unsigned long long fA0,fA8;unsigned int fB0;Message_13CB7D0(){f38=0;f40=0;f48=0;f88=0;f90=0;f98=0;fA0=0;fA8=0;fB0=0;::google::protobuf::internal::GetEmptyString();for(int i=0;i<2;++i)a30[i]=0;f50=g_0000000141CFBD30;f78=g_0000000141CFBD30;f68=0;f58=0;f60=0;f70=0;f80=0;}};
// Initializes message defaults and two shared empty strings.
// 0x000000014133D380
Message_13CB7D0* sub_000000014133D380(Message_13CB7D0* p){return new(p)Message_13CB7D0;}
