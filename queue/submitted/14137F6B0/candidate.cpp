// Releases the two shared references the object holds, the one at +0x68 first.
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

struct SharedPtr_000000014137F6B0
{
    ~SharedPtr_000000014137F6B0()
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

struct Object_000000014137F6B0
{
    char aUnknown00[0x58];
    SharedPtr_000000014137F6B0 tLow;                    // 0x58
    SharedPtr_000000014137F6B0 tHigh;                   // 0x68
};

// 0x000000014137F6B0
void sub_000000014137F6B0(Object_000000014137F6B0* pObject)
{
    pObject->~Object_000000014137F6B0();
}
