extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct InlineString16_000000014151B160
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16_000000014151B160()
        : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
};

extern char g_0000000141820D00[];   // 0x0000000141820D00
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140713320();   // 0x0000000140713320

struct Repeated_000000014151B160
{
    void* pData;                            // 0x00
    void* pRep;                             // 0x08
    int nSize;                              // 0x10

    Repeated_000000014151B160() : pData(nullptr), pRep(nullptr), nSize(0) {}
};

struct Object_000000014151B160
{
    void* pVtbl;                            // 0x00
    InlineString16_000000014151B160 tName;  // 0x08
    long long n30;                          // 0x30
    ProtoString_1413B9650* pText;           // 0x38
    long long n40;                          // 0x40
    long long n48;                          // 0x48
    long long n50;                          // 0x50
    Repeated_000000014151B160 tItems;       // 0x58

    Object_000000014151B160();
};

// Generated protobuf message constructor: installs the vtable, starts the name as an empty inline string and the
// repeated field empty, calls 0x140713320, then sets the defaults (the text from g_0000000141DEAF58, 0x50 to 1).
// 0x000000014151B160
Object_000000014151B160::Object_000000014151B160()
    : pVtbl(g_0000000141820D00)
{
    sub_0000000140713320();
    pText = g_0000000141DEAF58;
    n30 = 0;
    n40 = 0;
    n50 = 1;
    n48 = 0;
}
