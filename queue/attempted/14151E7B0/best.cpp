struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_0000000141820FB8[];   // 0x0000000141820FB8

void sub_0000000140713320();   // 0x0000000140713320

struct String_14151E7B0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14151E7B0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14151E7B0
{
    const void* pVtbl;

    Base_14151E7B0() { pVtbl = g_0000000141820FB8; }
};

struct Message_14151E7B0 : Base_14151E7B0
{
    String_14151E7B0 tName;                 // 0x08
    unsigned long long nHasBits;            // 0x30
    ProtoString_1413B9650* pFirst;          // 0x38
    ProtoString_1413B9650* pSecond;         // 0x40
    ProtoString_1413B9650* pThird;          // 0x48
    ProtoString_1413B9650* pFourth;         // 0x50
    void* pValue;                           // 0x58
    long long nValue;                       // 0x60

    Message_14151E7B0();
};

// 0x000000014151E7B0
Message_14151E7B0::Message_14151E7B0()
{
    sub_0000000140713320();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    nHasBits = 0;
    pFirst = pDefault;
    pSecond = pDefault;
    pThird = pDefault;
    pFourth = pDefault;
    pValue = 0;
    nValue = 0;
}
