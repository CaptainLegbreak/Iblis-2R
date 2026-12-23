// Constructor: builds the 0x108-byte base, starts the name string empty in its inline buffer, sets the class's
// vtable, clears the two pointers after the string and sets both counters to 1.
#include <new>

struct Owner_1401F2170
{
    Owner_1401F2170(void* pFirst, void* pSecond);   // 0x00000001401F2170
};
extern const char g_0000000141745B30[];   // 0x0000000141745B30

struct String_1406BD650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
};

struct Object_1406BD650
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x108 - 0x008];
    String_1406BD650 tName;                 // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138
    int n140;                               // 0x140
    int n144;                               // 0x144
};

// 0x00000001406BD650
Object_1406BD650* sub_00000001406BD650(Object_1406BD650* pThis, void* pArg1, void* pArg2)
{
    ((void*)new (pThis) Owner_1401F2170(pArg1, pArg2));
    pThis->tName.pData = pThis->tName.aBuffer;
    pThis->tName.nSize = 0;
    pThis->tName.nCapacity = 0x800000000000000Full;
    *pThis->tName.pData = 0;
    pThis->pVtbl = g_0000000141745B30;
    pThis->p130 = nullptr;
    pThis->p138 = nullptr;
    pThis->n140 = 1;
    pThis->n144 = 1;
    return pThis;
}
