#include "D2R/Allocator.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct HICON__;
typedef HICON__* HCURSOR;
extern "C" __declspec(dllimport) int __stdcall DestroyCursor(HCURSOR hCursor);   // 0x000000014154EED8

struct CursorArray_140B3C930
{
    HCURSOR* pData;            // 0x00
    unsigned long long nCount; // 0x08
    long long nCapacity;       // 0x10, negative when the storage is not owned
};

// Destroys every cursor in the array, frees its storage when owned, then frees the array itself.
// 0x0000000140B3C930
void sub_0000000140B3C930(CursorArray_140B3C930* pArray)
{
    for (HCURSOR* pCursor = pArray->pData, *pEnd = pArray->pData + pArray->nCount; pCursor != pEnd; ++pCursor)
        DestroyCursor(*pCursor);
    if (pArray->nCapacity >= 0)
    {
        HCURSOR* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
    GetAllocator()->Free(pArray);
}
