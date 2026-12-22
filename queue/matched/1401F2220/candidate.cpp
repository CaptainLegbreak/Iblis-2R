// Constructor: builds the 0x108-byte base, starts the name string empty in its inline buffer, sets the class's
// vtable, clears the two pointers after the string, copies a 16-byte default from a global, and sets the flag.
#include <new>

struct Owner_1401F2170
{
    Owner_1401F2170(void* pFirst, void* pSecond);   // 0x00000001401F2170
};
extern const char g_0000000141721528[];   // 0x0000000141721528

struct String_1401F2220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
};

struct Value16_1401F2220
{
    int aValues[4];
};
extern Value16_1401F2220 g_00000001419966E8;   // 0x00000001419966E8

struct Object_1401F2220
{
    const void* volatile pVtbl;             // 0x000: volatile stands in for the compiler-written vptr
    char unk0x008[0x108 - 0x008];
    String_1401F2220 tName;                 // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138
    Value16_1401F2220 tValue;               // 0x140
    bool b150;                              // 0x150
    int n154;                               // 0x154
};

// 0x00000001401F2220
Object_1401F2220* sub_00000001401F2220(Object_1401F2220* pThis, void* pArg1, void* pArg2)
{
    ((void*)new (pThis) Owner_1401F2170(pArg1, pArg2));
    pThis->tName.pData = pThis->tName.aBuffer;
    pThis->tName.nSize = 0;
    pThis->tName.nCapacity = 0x800000000000000Full;
    *pThis->tName.pData = 0;
    pThis->p130 = nullptr;
    pThis->p138 = nullptr;
    pThis->pVtbl = g_0000000141721528;
    pThis->tValue = g_00000001419966E8;
    pThis->b150 = true;
    pThis->n154 = 0;
    return pThis;
}
