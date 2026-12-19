extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_000000014098C520Strc;
void sub_000000014098C520(sub_000000014098C520Strc* p);   // 0x000000014098C520

struct RefCount_14085E830
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C

    void DecWeak()
    {
        long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }

    void DecRef()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecWeak();
        }
    }
};

struct SharedPtr_14085E830
{
    void* pObject;
    RefCount_14085E830* pRep;

    ~SharedPtr_14085E830()
    {
        if (pRep)
            pRep->DecRef();
    }
};

struct Owner_14085E830
{
    char pad00[0x88];
    SharedPtr_14085E830 tFirst;             // 0x88
    SharedPtr_14085E830 tSecond;            // 0x98
    sub_000000014098C520Strc* pA8;          // 0xA8
    sub_000000014098C520Strc* pB0;          // 0xB0

    ~Owner_14085E830();
};

// Releases the two handles (0x14098C520), then the two shared references.
// 0x000000014085E830
Owner_14085E830::~Owner_14085E830()
{
    if (pB0)
        sub_000000014098C520(pB0);
    if (pA8)
        sub_000000014098C520(pA8);
}
