extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_140CDB560
{
    ~SharedPtr_140CDB560()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    char unk[0x10];
    void* pObject;                              // 0x10
    RefCount_00000001407D5F40* pRefCount;       // 0x18
};

// Destroys a shared pointer: drops its use count, destroying the object and then dropping the weak count.
// 0x0000000140CDB560
void sub_0000000140CDB560(SharedPtr_140CDB560* pShared)
{
    pShared->~SharedPtr_140CDB560();
}
