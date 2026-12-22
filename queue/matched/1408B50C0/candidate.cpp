extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short volatile nRefs;          // +0x28
};

struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;      // +0x1A8
};

Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct SharedPointer_1408B50C0
{
    SharedObject* pShared;

    ~SharedPointer_1408B50C0()
    {
        SharedObject* pObjectLocal = pShared;
    SharedObject*& pObject = pObjectLocal;
        if (pObject && _InterlockedExchangeAdd16(&pObject->nRefs, -1) == 1)
        {
            pObject->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pObject);
        }
    }
};

// Destroys a range of shared pointers, dropping each one's reference.
// 0x00000001408B50C0
void sub_00000001408B50C0(SharedPointer_1408B50C0* pFirst, SharedPointer_1408B50C0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~SharedPointer_1408B50C0();
}
