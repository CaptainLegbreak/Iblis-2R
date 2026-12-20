#include <new>
// Constructor: takes this class's type id, clears the members, then sizes the slot array to 128 empty entries.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern long volatile g_0000000141EBB248;   // 0x0000000141EBB248
extern const char g_00000001417B94E8[];   // 0x00000001417B94E8

struct Array_140816520
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520

struct Slot_140FC5380
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    Slot_140FC5380() : p00(0), p08(0) {}
};

inline int GetTypeId_0000000140FC5380()
{
    static int s_nId = _InterlockedExchangeAdd(&g_0000000141EBB248, 1);
    return s_nId;
}

struct Object_0000000140FC5380
{
    const void* pVtbl;      // 0x00
    int volatile n08;       // 0x08
    int volatile n0C;       // 0x0C
    int nTypeId;            // 0x10
    char _pad14[0x04];
    void* p18;              // 0x18
    void* p20;              // 0x20
    int n28;                // 0x28
    void* p30;              // 0x30
    void* p38;              // 0x38
    int n40;                // 0x40
    void* p48;              // 0x48
    void* p50;              // 0x50
    int n58;                // 0x58
    void* p60;              // 0x60
    Array_140816520 tSlots; // 0x68
};

// 0x0000000140FC5380
Object_0000000140FC5380* sub_0000000140FC5380(Object_0000000140FC5380* pThis)
{
    int nTypeId = GetTypeId_0000000140FC5380();
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->nTypeId = nTypeId;
    pThis->pVtbl = g_00000001417B94E8;
    pThis->p18 = 0;
    pThis->p20 = 0;
    pThis->n28 = 0;
    pThis->p30 = 0;
    pThis->p38 = 0;
    pThis->n40 = 0;
    pThis->p48 = 0;
    pThis->p50 = 0;
    pThis->n58 = 0;
    pThis->p60 = 0;
    pThis->tSlots.pData = 0;
    pThis->tSlots.nSize = 0;
    pThis->tSlots.nCapacity = 0;
    if (sub_0000000140816520(&pThis->tSlots, 0x80))
    {
        Slot_140FC5380* pSlot = (Slot_140FC5380*)pThis->tSlots.pData;
        Slot_140FC5380* pEnd = pSlot + 0x80;
        for (; pSlot != pEnd; ++pSlot)
        {
            new (pSlot) Slot_140FC5380();
        }
        pThis->tSlots.nSize = 0x80;
    }
    return pThis;
}
