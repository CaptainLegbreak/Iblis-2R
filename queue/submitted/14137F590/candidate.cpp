// Releases the two shared references the object holds, the one at +0x48 first.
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

struct SharedPtr_000000014137F590
{
    ~SharedPtr_000000014137F590()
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

struct Object_000000014137F590
{
    SharedPtr_000000014137F590 tLow;                    // 0x00
    char aUnknown10[0x38];
    SharedPtr_000000014137F590 tHigh;                   // 0x48
};

// 0x000000014137F590
void sub_000000014137F590(Object_000000014137F590* pObject)
{
    pObject->~Object_000000014137F590();
}
