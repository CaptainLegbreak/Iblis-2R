// Releases the two shared references the object holds, the one at +0x38 first.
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

struct SharedPtr_00000001412F0CB0
{
    ~SharedPtr_00000001412F0CB0()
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

    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

struct Object_00000001412F0CB0
{
    SharedPtr_00000001412F0CB0 tFirst;          // 0x00
    char aUnknown10[0x28];                      // 0x10
    SharedPtr_00000001412F0CB0 tSecond;         // 0x38
};

// 0x00000001412F0CB0
void sub_00000001412F0CB0(Object_00000001412F0CB0* pObject)
{
    pObject->~Object_00000001412F0CB0();
}
