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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_1407FD990(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct RefCounted_1407E9A20
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefCount;                // 0x08
};
struct RefArray_1407E9A20
{
    RefCounted_1407E9A20** pData;           // 0x00
    unsigned int nCount;                    // 0x08
};
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20

struct Shared_1407FD990
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

extern const char g_0000000141756768[];   // 0x0000000141756768

struct Buffer_1407FD990
{
    void* pData;
    void Release()
    {
        if (pData)
            FreeMemory_1407FD990(pData);
        pData = nullptr;
    }
    void Reset()
    {
        if (pData)
        {
            FreeMemory_1407FD990(pData);
            pData = nullptr;
        }
    }
};

struct Object_1407FD990
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x08];
    Shared_1407FD990* pShared;              // 0x10
    RefArray_1407E9A20 tArray;              // 0x18
    Buffer_1407FD990 tBuffer28;                        // 0x28
    char unk0x30[0x30];
    Buffer_1407FD990 tBuffer60;                        // 0x60
};

// Scalar deleting destructor: frees the buffers at 0x60 and 0x28, releases the array at 0x18, drops the
// shared reference at 0x10, and frees the object when bit 0 of the flags is set.
// 0x00000001407FD990
Object_1407FD990* sub_00000001407FD990(Object_1407FD990* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141756768;
    pThis->tBuffer60.Release();
    pThis->tBuffer28.Reset();
    sub_00000001407E9A20(&pThis->tArray);
    Shared_1407FD990* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        FreeMemory_1407FD990(pShared);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
