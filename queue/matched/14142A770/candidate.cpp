// A message constructor: an empty name string, the empty-string setup call, two string fields pointed at the shared empty string, then cleared scalar fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_00000001418111D0[];   // 0x00000001418111D0

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_14142A770
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14142A770()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14142A770
{
    const void* pVtbl;

    Base_14142A770() { pVtbl = g_00000001418111D0; }
};

struct Object_14142A770 : Base_14142A770
{
    String_14142A770 tName;                 // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    int n44;                                // 0x44
    ProtoString_1413B9650* pFirst;          // 0x48
    ProtoString_1413B9650* pSecond;         // 0x50

    Object_14142A770();
};

// 0x000000014142A770
Object_14142A770::Object_14142A770()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pFirst = pEmpty;
    pSecond = pEmpty;
    nCachedSize = 0;
    n38 = 0;
    n3C = 0;
    n40 = 0;
    n44 = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
}
