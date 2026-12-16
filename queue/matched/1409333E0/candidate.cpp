inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern int g_0000000141D38140;   // 0x0000000141D38140

struct Flags_1409333E0
{
    unsigned char nValue;                   // 0x00
    unsigned char bFirst : 1;               // 0x01
    unsigned char bSecond : 1;
    unsigned char nRest : 6;

    Flags_1409333E0()
    {
        bFirst = 0;
        bSecond = 0;
        nValue = 0;
    }
};

struct Inner_1409333E0
{
    char pad0x00[0x08];
};
void sub_00000001407E4D20(Inner_1409333E0* pInner);   // 0x00000001407E4D20

struct Object_1409333E0
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    int aValues[3];                         // 0x10
    char pad0x1C[0x0C];
    int n28;                                // 0x28
    char pad0x2C[0x04];
    int n30;                                // 0x30
    Flags_1409333E0 tFlags;                 // 0x34
    unsigned char n36;                      // 0x36
    char pad0x37[0x01];
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    Inner_1409333E0 tInner;                 // 0x50
    int n58;                                // 0x58
    int aLimits[3];                         // 0x5C
    unsigned char bFlag : 1;                // 0x68
};

// 0x00000001409333E0
void sub_00000001409333E0(Object_1409333E0* pThis)
{
    if (pThis->pEnd)
    {
        pThis->pEnd = nullptr;
        pThis->pBegin = nullptr;
    }
    pThis->aValues[0] = g_0000000141D38140;
    pThis->aValues[1] = g_0000000141D38140;
    pThis->aValues[2] = g_0000000141D38140;
    pThis->n28 = 0;
    pThis->n30 = 0;
    pThis->p38 = nullptr;
    pThis->n36 = 0;
    pThis->p40 = nullptr;
    pThis->p48 = nullptr;
    new (&pThis->tFlags) Flags_1409333E0;
    sub_00000001407E4D20(&pThis->tInner);
    pThis->bFlag = 0;
    pThis->n58 = 0;
    pThis->aLimits[0] = g_0000000141D38140;
    pThis->aLimits[1] = g_0000000141D38140;
    pThis->aLimits[2] = g_0000000141D38140;
}
