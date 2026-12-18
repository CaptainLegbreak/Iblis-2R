extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0

struct sub_00000001412196E0_RefCounted
{
    void* pVTable;                                   // +0x00
    long nRefCount;                                  // +0x08
    int nPad0C;                                      // +0x0C
};

// Release: drops a reference and frees the 16-byte object at zero.
// 0x00000001412196E0
long sub_00000001412196E0(sub_00000001412196E0_RefCounted* pObject)
{
    long nCount = _InterlockedExchangeAdd(&pObject->nRefCount, -1) - 1;
    if (nCount == 0)
    {
        delete pObject;
    }

    return nCount;
}
