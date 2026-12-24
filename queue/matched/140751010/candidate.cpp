#include <cstring>
#include <algorithm>
extern "C" void _mm_pause(void);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchangePointer)

struct Control_140B431C0;
void* sub_0000000140B43680(Control_140B431C0* pControl, size_t nAlign, size_t nSize);   // 0x0000000140B43680
void sub_0000000140B437E0(Control_140B431C0* pControl, void* p);   // 0x0000000140B437E0

struct LockedObject
{
    char unk0x00[0x20];
    Control_140B431C0* pResource;           // 0x20
    void* volatile pLock;                   // 0x28: holds its own address while taken
};

struct SpinLockGuard_140751010
{
    void* volatile* pLock;

    SpinLockGuard_140751010(void* volatile* pLockIn) : pLock(pLockIn)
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
    ~SpinLockGuard_140751010() { *pLock = nullptr; }
};

// Reallocates a block from the pool under the object's spin lock: a new block, the old contents copied up to the
// smaller size, the old block freed.
// 0x0000000140751010
void* sub_0000000140751010(LockedObject* pObject, void* pOld, size_t nSize, size_t nAlign)
{
    SpinLockGuard_140751010 tGuard(&pObject->pLock);
    void* pNew = sub_0000000140B43680(pObject->pResource, nAlign, nSize);
    if (!pNew)
        return nullptr;
    if (pOld)
    {
        memcpy(pNew, pOld, std::min(nSize, ((const size_t*)pOld)[-1] & ~3ull));
        sub_0000000140B437E0(pObject->pResource, pOld);
    }
    return pNew;
}
