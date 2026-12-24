extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_0000000140919980Strc;
void sub_0000000140919980(sub_0000000140919980Strc* p);   // 0x0000000140919980

struct RefCount_1407ED5E0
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

struct SharedPtr_1407ED5E0
{
    void* pObject;
    RefCount_1407ED5E0* pRep;

    ~SharedPtr_1407ED5E0()
    {
        if (pRep)
            pRep->DecRef();
    }
};

struct Owner_1407ED5E0
{
    char pad00[0x88];
    SharedPtr_1407ED5E0 tFirst;             // 0x88
    SharedPtr_1407ED5E0 tSecond;            // 0x98
    sub_0000000140919980Strc* pA8;          // 0xA8
    sub_0000000140919980Strc* pB0;          // 0xB0

    ~Owner_1407ED5E0();
};

// Releases the two handles (0x140919980), then the two shared references.
// 0x00000001407ED5E0
Owner_1407ED5E0::~Owner_1407ED5E0()
{
    if (pB0)
        sub_0000000140919980(pB0);
    if (pA8)
        sub_0000000140919980(pA8);
}
