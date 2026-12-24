#include <intrin.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_14078C870(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct RefCounted_140778900
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefCount;                // 0x08
};
struct RefArray_140778900
{
    RefCounted_140778900** pData;           // 0x00
    unsigned int nCount;                    // 0x08
};
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900

struct Shared_14078C870
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

extern const char g_0000000141669640[];   // 0x0000000141669640

struct Buffer_14078C870
{
    void* pData;
    void Release()
    {
        if (pData)
            FreeMemory_14078C870(pData);
        pData = nullptr;
    }
    void Reset()
    {
        if (pData)
        {
            FreeMemory_14078C870(pData);
            pData = nullptr;
        }
    }
};

struct Object_14078C870
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x08];
    Shared_14078C870* pShared;              // 0x10
    RefArray_140778900 tArray;              // 0x18
    Buffer_14078C870 tBuffer28;                        // 0x28
    char unk0x30[0x30];
    Buffer_14078C870 tBuffer60;                        // 0x60
};

// Scalar deleting destructor: frees the buffers at 0x60 and 0x28, releases the array at 0x18, drops the
// shared reference at 0x10, and frees the object when bit 0 of the flags is set.
// 0x000000014078C870
Object_14078C870* sub_000000014078C870(Object_14078C870* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141669640;
    pThis->tBuffer60.Release();
    pThis->tBuffer28.Reset();
    sub_0000000140778900(&pThis->tArray);
    Shared_14078C870* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        FreeMemory_14078C870(pShared);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
