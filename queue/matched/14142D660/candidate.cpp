extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_0000000141811428[];   // 0x0000000141811428
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct InlineString_14142D660
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;   // top bit: pData is the local buffer
    char pBuffer[0x10];
};

struct Repeated_14142D660
{
    long long n00;
    long long n08;
    int n10;
};

struct Message_14142D660
{
    const void* pVTable;                // 0x00
    InlineString_14142D660 Name;        // 0x08
    unsigned aHasBits[1];               // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    int n3C;                            // 0x3C
    bool b40;                           // 0x40
    int n44;                            // 0x44
    int n48;                            // 0x48
    int n4C;                            // 0x4C
    ProtoString_1413B9650* p50;         // 0x50
    Repeated_14142D660 Items;           // 0x58

    Message_14142D660();
};

// Message constructor: empty inline name and repeated field, shared defaults initialised, then its fields cleared.
// 0x000000014142D660
Message_14142D660::Message_14142D660()
{
    pVTable = (const void*)g_0000000141811428;
    Name.nSize = 0;
    char* pBuffer = Name.pBuffer;
    Name.pData = pBuffer;
    Name.nCapacity = 0x800000000000000Full;
    Name.pData[0] = 0;
    Items.n00 = 0;
    Items.n08 = 0;
    Items.n10 = 0;
    ::google::protobuf::internal::GetEmptyString();
    p50 = g_0000000141DEAF58;
    n34 = 0;
    n38 = 0;
    n3C = 0;
    b40 = false;
    n44 = 0;
    n48 = 0;
    n4C = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
}
