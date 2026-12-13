struct Buffer_14099B3B0
{
    void* pBegin;   // 0x00
    void* p08;      // 0x08
    void* pData;    // 0x10
};

struct Object_14099B3B0
{
    char pad00[0x50];
    void* p50;                       // 0x50
    char pad58[0xA0 - 0x58];
    bool bA0;                        // 0xA0
    char padA1[0xB0 - 0xA1];
    void* pB0;                       // 0xB0
    void* pB8;                       // 0xB8
    void* pC0;                       // 0xC0
    unsigned char nC8;               // 0xC8
    char padC9[0xD0 - 0xC9];
    void* pD0;                       // 0xD0
    unsigned char nD8;               // 0xD8
    char padD9[0x138 - 0xD9];
    void* p138;                      // 0x138
    Buffer_14099B3B0* pFirst;        // 0x140
    Buffer_14099B3B0* pSecond;       // 0x148
    void* p150;                      // 0x150
    void* p158;                      // 0x158
};

// Copies the bound buffers and values into the working fields.
// 0x000000014099B3B0
void sub_000000014099B3B0(Object_14099B3B0* pThis)
{
    pThis->p50 = pThis->p138;
    pThis->pB0 = pThis->pFirst->pData;
    Buffer_14099B3B0* pSecond = pThis->pSecond;
    pThis->pB8 = (pSecond && pSecond->pBegin) ? pSecond->pData : nullptr;
    pThis->pC0 = pThis->p158;
    pThis->pD0 = pThis->p150;
    pThis->nC8 = 7;
    pThis->nD8 = 1;
    pThis->bA0 = true;
}
