// A message constructor: an empty name string, the registration call, then a cleared field and two string
// fields pointing at the shared default empty string.
extern const char g_00000001418206E8[];   // 0x00000001418206E8

void sub_0000000140713320();   // 0x0000000140713320

struct ProtoString_141519880;
extern ProtoString_141519880* const g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_141519880
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141519880()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141519880
{
    const void* pVtbl;

    Base_141519880() { pVtbl = g_00000001418206E8; }
};

struct Object_141519880 : Base_141519880
{
    String_141519880 tName;                        // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_141519880* pFirst;                 // 0x38
    ProtoString_141519880* pSecond;                // 0x40

    Object_141519880();
};

// 0x0000000141519880
Object_141519880::Object_141519880()
{
    sub_0000000140713320();
    ProtoString_141519880* pDefault = g_0000000141DEAF58;
    pUnk30 = nullptr;
    pFirst = pDefault;
    pSecond = pDefault;
}
