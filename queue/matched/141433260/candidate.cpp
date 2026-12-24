// A message constructor: an empty name string, the empty-string setup call, then four string fields pointed at the shared empty string and three cleared fields.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_0000000141811B30[];   // 0x0000000141811B30

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_141433260
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141433260()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141433260
{
    const void* pVtbl;

    Base_141433260() { pVtbl = g_0000000141811B30; }
};

struct Object_141433260 : Base_141433260
{
    String_141433260 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_1413B9650* pFirst;          // 0x38
    ProtoString_1413B9650* pSecond;         // 0x40
    ProtoString_1413B9650* pThird;          // 0x48
    ProtoString_1413B9650* pFourth;         // 0x50
    int nUnk58;                             // 0x58
    bool bUnk5C;                            // 0x5C
    void* pUnk60;                           // 0x60

    Object_141433260();
};

// 0x0000000141433260
Object_141433260::Object_141433260()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pFirst = pEmpty;
    pSecond = pEmpty;
    pThird = pEmpty;
    pFourth = pEmpty;
    nUnk58 = 0;
    bUnk5C = false;
    pUnk60 = nullptr;
}
