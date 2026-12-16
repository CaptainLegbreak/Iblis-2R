// Releases the two shared references the object holds, the one at +0x20 first.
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

struct SharedPtr_0000000141389C40
{
    ~SharedPtr_0000000141389C40()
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

struct Object_0000000141389C40
{
    char aUnknown00[0x10];
    SharedPtr_0000000141389C40 tLow;                    // 0x10
    SharedPtr_0000000141389C40 tHigh;                   // 0x20
};

// 0x0000000141389C40
void sub_0000000141389C40(Object_0000000141389C40* pObject)
{
    pObject->~Object_0000000141389C40();
}
