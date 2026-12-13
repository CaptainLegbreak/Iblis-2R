// A message constructor: an empty name string, the registration call, then a cleared field and two string
// fields pointing at the shared default empty string.
extern const char g_000000014180A138[];   // 0x000000014180A138

void sub_0000000140713320();   // 0x0000000140713320

struct ProtoString_141420F10;
extern ProtoString_141420F10* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_141420F10
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141420F10()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141420F10
{
    const void* pVtbl;

    Base_141420F10() { pVtbl = g_000000014180A138; }
};

struct Object_141420F10 : Base_141420F10
{
    String_141420F10 tName;                        // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_141420F10* pFirst;                 // 0x38
    ProtoString_141420F10* pSecond;                // 0x40

    Object_141420F10();
};

// 0x0000000141420F10
Object_141420F10::Object_141420F10()
{
    sub_0000000140713320();
    ProtoString_141420F10* pDefault = g_0000000141DEAF58;
    pUnk30 = nullptr;
    pFirst = pDefault;
    pSecond = pDefault;
}
