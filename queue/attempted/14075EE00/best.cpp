struct String_14075EE00;
extern const char g_0000000141752838[];   // 0x0000000141752838
extern String_14075EE00* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140713320();   // 0x0000000140713320

struct Message_14075EE00
{
    const void* pVtbl;               // 0x00
    void* pMetadata;                 // 0x08
    long long nHasBits;              // 0x10
    String_14075EE00* pName;         // 0x18
    void* pRepeated;                 // 0x20
    long long nRepeatedSize;         // 0x28
    int nRepeatedCapacity;           // 0x30
    void* p38;                       // 0x38
    void* p40;                       // 0x40
    void* p48;                       // 0x48
    void* p50;                       // 0x50
    int n58;                         // 0x58
};

// 0x000000014075EE00
Message_14075EE00* sub_000000014075EE00(Message_14075EE00* pThis)
{
    pThis->pVtbl = g_0000000141752838;
    pThis->pMetadata = nullptr;
    pThis->pRepeated = nullptr;
    pThis->nRepeatedSize = 0;
    pThis->nRepeatedCapacity = 0;
    sub_0000000140713320();
    pThis->pName = g_0000000141DEAF58;
    pThis->nHasBits = 0;
    pThis->p38 = nullptr;
    pThis->p40 = nullptr;
    pThis->p48 = nullptr;
    pThis->n58 = 0;
    pThis->p50 = nullptr;
    return pThis;
}
