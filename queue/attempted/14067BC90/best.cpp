void* sub_00000001401F2170(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001401F2170
extern const char g_000000014173F810[];   // 0x000000014173F810

struct String_14067BC90
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    void Init()
    {
        pData = aInline;
        nLength = 0;
        nCapacity = 15;
        bInline = 1;
        aInline[0] = 0;
    }
};

struct Object_14067BC90
{
    const void* pVtbl;                      // 0x000
    unsigned char pad008[0x108 - 0x8];
    String_14067BC90 tName;                 // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138
    int n140;                               // 0x140
    unsigned short nFlags144;               // 0x144 (two bools, both set)
    void* p148;                             // 0x148
    int n150;                               // 0x150
    bool b154;                              // 0x154
};

// Constructs the object: runs the base constructor with the two arguments, empties its name and clears its fields.
// 0x000000014067BC90
Object_14067BC90* sub_000000014067BC90(Object_14067BC90* pThis, void* pArg1, void* pArg2)
{
    sub_00000001401F2170(pThis, pArg1, pArg2);
    pThis->tName.Init();
    pThis->pVtbl = g_000000014173F810;
    pThis->p130 = 0;
    pThis->p138 = 0;
    pThis->n140 = 0;
    pThis->nFlags144 = 0x101;
    pThis->p148 = 0;
    pThis->n150 = 0;
    pThis->b154 = false;
    return pThis;
}
