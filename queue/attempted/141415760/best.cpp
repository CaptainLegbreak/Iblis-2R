// A message constructor: an empty name string, the registration call, then a cleared field and two string
// fields pointing at the shared default empty string.
extern const char g_000000014180C808[];   // 0x000000014180C808

void sub_0000000140713320();   // 0x0000000140713320

struct ProtoString_141415760;
extern ProtoString_141415760* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_141415760
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141415760()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141415760
{
    const void* pVtbl;

    Base_141415760() { pVtbl = g_000000014180C808; }
};

struct Object_141415760 : Base_141415760
{
    String_141415760 tName;                        // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_141415760* pFirst;                 // 0x38
    ProtoString_141415760* pSecond;                // 0x40

    Object_141415760();
};

// 0x0000000141415760
Object_141415760::Object_141415760()
{
    sub_0000000140713320();
    ProtoString_141415760* pDefault = g_0000000141DEAF58;
    pUnk30 = nullptr;
    pFirst = pDefault;
    pSecond = pDefault;
}
