// A message constructor: an empty name string, the registration call, then a cleared field and two string
// fields pointing at the shared default empty string.
extern const char g_0000000141820D60[];   // 0x0000000141820D60

void sub_0000000140713320();   // 0x0000000140713320

struct ProtoString_14151BDD0;
extern ProtoString_14151BDD0* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_14151BDD0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14151BDD0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14151BDD0
{
    const void* pVtbl;

    Base_14151BDD0() { pVtbl = g_0000000141820D60; }
};

struct Object_14151BDD0 : Base_14151BDD0
{
    String_14151BDD0 tName;                        // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_14151BDD0* pFirst;                 // 0x38
    ProtoString_14151BDD0* pSecond;                // 0x40

    Object_14151BDD0();
};

// 0x000000014151BDD0
Object_14151BDD0::Object_14151BDD0()
{
    sub_0000000140713320();
    ProtoString_14151BDD0* pDefault = g_0000000141DEAF58;
    pUnk30 = nullptr;
    pFirst = pDefault;
    pSecond = pDefault;
}
