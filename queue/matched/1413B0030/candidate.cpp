#include "D2R/Allocator.h"

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
extern const char g_0000000141726340[];   // 0x0000000141726340
extern const char g_00000001417262D8[];   // 0x00000001417262D8

struct WideString_1413B0030
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is in the local buffer
};

struct Writer_1413B0030
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x18];                    // 0x08
    wchar_t* pBegin;                        // 0x20
    wchar_t* pEnd;                          // 0x28
    char _unk0x30[0x8];                     // 0x30
    WideString_1413B0030 sText;             // 0x38
};

// Scalar deleting destructor: commits the written length to the string, frees it, restores the base vtable and
// frees the object when bit 0 of the flags is set.
// 0x00000001413B0030
Writer_1413B0030* sub_00000001413B0030(Writer_1413B0030* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141726340;
    unsigned long long nLength = pThis->pEnd - pThis->pBegin;
    if (nLength > pThis->sText.nSize)
    {
        pThis->sText.pData[nLength] = 0;
        pThis->sText.nSize = nLength;
    }
    if (pThis->sText.nCapacity >= 0)
    {
        wchar_t* p = pThis->sText.pData;
        sub_0000000140B3AC60()->Free(p);
    }
    pThis->pVtbl = g_00000001417262D8;
    if (nFlags & 1)
        operator delete(pThis, sizeof(Writer_1413B0030));
    return pThis;
}
