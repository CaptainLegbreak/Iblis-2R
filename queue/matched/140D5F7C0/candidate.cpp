extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_140D5F7C0
{
    ~SharedPtr_140D5F7C0()
    {
        RefCount_0000000140847080* pCount = pRefCount;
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
    RefCount_0000000140847080* pRefCount;       // 0x18
};

// Destroys a shared pointer: drops its use count, destroying the object and then dropping the weak count.
// 0x0000000140D5F7C0
void sub_0000000140D5F7C0(SharedPtr_140D5F7C0* pShared)
{
    pShared->~SharedPtr_140D5F7C0();
}
