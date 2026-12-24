void* sub_0000000140603A00(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140603A00
extern const void* g_0000000141633FE8[];   // 0x0000000141633FE8
extern bool g_0000000141DCF25F;   // 0x0000000141DCF25F

struct String_1401B06B0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    __forceinline void Init()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000F;
        pData[0] = 0;
    }
};

struct Object_1401B06B0
{
    const void* pVtbl;                      // 0x000
    char aUnknown008[0x450];
    bool bFlag458;                          // 0x458
    char aUnknown459[0xFF];
    String_1401B06B0 tFirst;                // 0x558
    String_1401B06B0 tSecond;               // 0x580
    void* p5A8;                             // 0x5A8
    void* p5B0;                             // 0x5B0
    void* p5B8;                             // 0x5B8
    int n5C0;                               // 0x5C0
    int n5C4;                               // 0x5C4
    int n5C8;                               // 0x5C8
    void* p5D0;                             // 0x5D0
};

// Constructor: the base part (0x140603A00, same arguments), then two empty strings and the defaults; the flag at 0x458 follows a global switch.
// 0x00000001401B06B0
Object_1401B06B0* sub_00000001401B06B0(Object_1401B06B0* pThis, void* pArg1, void* pArg2)
{
    sub_0000000140603A00(pThis, pArg1, pArg2);
    pThis->pVtbl = g_0000000141633FE8;
    pThis->tFirst.Init();
    pThis->tSecond.Init();
    bool bSwitch = g_0000000141DCF25F;
    pThis->p5A8 = nullptr;
    pThis->p5B0 = nullptr;
    pThis->p5B8 = nullptr;
    pThis->n5C0 = 0;
    pThis->n5C4 = -1;
    pThis->n5C8 = 6;
    pThis->p5D0 = nullptr;
    if (bSwitch)
        pThis->bFlag458 = true;
    return pThis;
}
