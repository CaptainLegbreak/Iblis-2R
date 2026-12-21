#include <cstring>
#include <algorithm>
extern "C" void _mm_pause(void);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchangePointer)

struct Control_140BBD210;
void* sub_0000000140BBD990(Control_140BBD210* pControl, size_t nAlign, size_t nSize);   // 0x0000000140BBD990
void sub_0000000140BBDAF0(Control_140BBD210* pControl, void* p);   // 0x0000000140BBDAF0

struct LockedObject
{
    char unk0x00[0x20];
    Control_140BBD210* pResource;           // 0x20
    void* volatile pLock;                   // 0x28: holds its own address while taken
};

struct SpinLockGuard_1407C1860
{
    void* volatile* pLock;

    SpinLockGuard_1407C1860(void* volatile* pLockIn) : pLock(pLockIn)
    {
        while (_InterlockedExchangePointer(pLock, (void*)pLock))
        {
            do
            {
                _mm_pause();
            }
            while (*pLock);
        }
    }
    ~SpinLockGuard_1407C1860() { *pLock = nullptr; }
};

// Reallocates a block from the pool under the object's spin lock: a new block, the old contents copied up to the
// smaller size, the old block freed.
// 0x00000001407C1860
void* sub_00000001407C1860(LockedObject* pObject, void* pOld, size_t nSize, size_t nAlign)
{
    SpinLockGuard_1407C1860 tGuard(&pObject->pLock);
    void* pNew = sub_0000000140BBD990(pObject->pResource, nAlign, nSize);
    if (!pNew)
        return nullptr;
    if (pOld)
    {
        memcpy(pNew, pOld, std::min(nSize, ((const size_t*)pOld)[-1] & ~3ull));
        sub_0000000140BBDAF0(pObject->pResource, pOld);
    }
    return pNew;
}
