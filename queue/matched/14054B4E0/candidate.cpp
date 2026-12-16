// Releases the two shared references the object holds, the one at +0x10 first.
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

struct SharedPtr_000000014054B4E0
{
    ~SharedPtr_000000014054B4E0()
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

    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

struct Object_000000014054B4E0
{
    SharedPtr_000000014054B4E0 tFirst;          // 0x00
    SharedPtr_000000014054B4E0 tSecond;         // 0x10
};

// 0x000000014054B4E0
void sub_000000014054B4E0(Object_000000014054B4E0* pObject)
{
    pObject->~Object_000000014054B4E0();
}
