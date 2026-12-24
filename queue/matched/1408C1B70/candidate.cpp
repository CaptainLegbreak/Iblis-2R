inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Flags_1408C1B70
{
    unsigned char nValue;                   // 0x00
    unsigned char bFirst : 1;               // 0x01
    unsigned char bSecond : 1;
    unsigned char nRest : 6;

    Flags_1408C1B70()
    {
        bFirst = 0;
        bSecond = 0;
        nValue = 0;
    }
};

struct Inner_1408C1B70
{
    char pad0x00[0x08];
};
void sub_0000000140773C00(Inner_1408C1B70* pInner);   // 0x0000000140773C00

struct Object_1408C1B70
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    int aValues[3];                         // 0x10
    char pad0x1C[0x0C];
    int n28;                                // 0x28
    char pad0x2C[0x04];
    int n30;                                // 0x30
    Flags_1408C1B70 tFlags;                 // 0x34
    unsigned char n36;                      // 0x36
    char pad0x37[0x01];
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    Inner_1408C1B70 tInner;                 // 0x50
    int n58;                                // 0x58
    int aLimits[3];                         // 0x5C
    unsigned char bFlag : 1;                // 0x68
};

// 0x00000001408C1B70
void sub_00000001408C1B70(Object_1408C1B70* pThis)
{
    if (pThis->pEnd)
    {
        pThis->pEnd = nullptr;
        pThis->pBegin = nullptr;
    }
    pThis->aValues[0] = g_0000000141C48F60;
    pThis->aValues[1] = g_0000000141C48F60;
    pThis->aValues[2] = g_0000000141C48F60;
    pThis->n28 = 0;
    pThis->n30 = 0;
    pThis->p38 = nullptr;
    pThis->n36 = 0;
    pThis->p40 = nullptr;
    pThis->p48 = nullptr;
    new (&pThis->tFlags) Flags_1408C1B70;
    sub_0000000140773C00(&pThis->tInner);
    pThis->bFlag = 0;
    pThis->n58 = 0;
    pThis->aLimits[0] = g_0000000141C48F60;
    pThis->aLimits[1] = g_0000000141C48F60;
    pThis->aLimits[2] = g_0000000141C48F60;
}
