// Constructor: builds the 0x108-byte base, starts the name string empty in its inline buffer, sets the class's
// vtable, clears the two pointers after the string and sets the counters and flags.
#include <new>

struct Owner_1401F2170
{
    Owner_1401F2170(void* pFirst, void* pSecond);   // 0x00000001401F2170
};
extern const char g_000000014173F810[];   // 0x000000014173F810

struct String_14067BC90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
};

struct Object_14067BC90
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x108 - 0x008];
    String_14067BC90 tName;                 // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138
    int n140;                               // 0x140
    bool b144;                              // 0x144
    bool b145;                              // 0x145
    void* p148;                             // 0x148
    int n150;                               // 0x150
    bool b154;                              // 0x154
};

// 0x000000014067BC90
Object_14067BC90* sub_000000014067BC90(Object_14067BC90* pThis, void* pArg1, void* pArg2)
{
    ((void*)new (pThis) Owner_1401F2170(pArg1, pArg2));
    pThis->tName.pData = pThis->tName.aBuffer;
    pThis->tName.nSize = 0;
    pThis->tName.nCapacity = 0x800000000000000Full;
    *pThis->tName.pData = 0;
    pThis->pVtbl = g_000000014173F810;
    pThis->p130 = nullptr;
    pThis->p138 = nullptr;
    pThis->n140 = 0;
    pThis->b144 = true;
    pThis->b145 = true;
    pThis->p148 = nullptr;
    pThis->n150 = 0;
    pThis->b154 = false;
    return pThis;
}
