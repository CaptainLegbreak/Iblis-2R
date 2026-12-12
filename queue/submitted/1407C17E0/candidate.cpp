extern "C" void _mm_pause(void);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchangePointer)

struct LockedObject
{
    char unk0x00[0x20];
    void* pResource;                        // 0x20
    void* volatile pLock;                   // 0x28: holds its own address while taken
};

void sub_0000000140BBDAF0(void* pResource);   // 0x0000000140BBDAF0

// 0x00000001407C17E0
void sub_00000001407C17E0(LockedObject* pObject)
{
    void* volatile* pLock = &pObject->pLock;
    while (_InterlockedExchangePointer(pLock, (void*)pLock))
    {
        do
        {
            _mm_pause();
        }
        while (*pLock);
    }

    sub_0000000140BBDAF0(pObject->pResource);
    *pLock = nullptr;
}
