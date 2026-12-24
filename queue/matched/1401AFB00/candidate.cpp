// Constructor: builds the 0x108-byte base, starts the name string empty in its inline buffer, sets the class's
// vtable, clears the two pointers after the string, copies a 16-byte default from a global, and sets the flag.
#include <new>

struct Owner_1401AFA50
{
    Owner_1401AFA50(void* pFirst, void* pSecond);   // 0x00000001401AFA50
};
extern const char g_00000001416352D8[];   // 0x00000001416352D8

struct String_1401AFB00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
};

struct Value16_1401AFB00
{
    int aValues[4];
};
extern Value16_1401AFB00 g_00000001418A7488;   // 0x00000001418A7488

struct Object_1401AFB00
{
    const void* volatile pVtbl;             // 0x000: volatile stands in for the compiler-written vptr
    char unk0x008[0x108 - 0x008];
    String_1401AFB00 tName;                 // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138
    Value16_1401AFB00 tValue;               // 0x140
    bool b150;                              // 0x150
    int n154;                               // 0x154
};

// 0x00000001401AFB00
Object_1401AFB00* sub_00000001401AFB00(Object_1401AFB00* pThis, void* pArg1, void* pArg2)
{
    ((void*)new (pThis) Owner_1401AFA50(pArg1, pArg2));
    pThis->tName.pData = pThis->tName.aBuffer;
    pThis->tName.nSize = 0;
    pThis->tName.nCapacity = 0x800000000000000Full;
    *pThis->tName.pData = 0;
    pThis->p130 = nullptr;
    pThis->p138 = nullptr;
    pThis->pVtbl = g_00000001416352D8;
    pThis->tValue = g_00000001418A7488;
    pThis->b150 = true;
    pThis->n154 = 0;
    return pThis;
}
