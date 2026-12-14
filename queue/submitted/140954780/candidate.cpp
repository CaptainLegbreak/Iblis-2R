extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

void sub_000000014090D6F0(void* pItem);   // 0x000000014090D6F0
// iblis: differs this caller passes the item pointer in rcx, which the release path reads
void sub_000000014091C340(void* pItem);   // 0x000000014091C340
// iblis: differs this caller passes the item pointer in rcx (tail call)

struct RefCount_140954780
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0C
};

struct Object_140954780
{
    void* pItem;                                // 0x00
    void* pObject;                              // 0x08
    RefCount_140954780* pRep;                   // 0x10
    void* pOwned;                               // 0x18

    ~Object_140954780();
};

// 0x0000000140954780
Object_140954780::~Object_140954780()
{
    if (pOwned)
        sub_000000014090D6F0(pOwned);
    RefCount_140954780* pCounts = pRep;
    if (pCounts)
    {
        if (_InterlockedExchangeAdd(&pCounts->nUses, -1) == 1)
        {
            pCounts->Destroy();
            long n = _InterlockedExchangeAdd(&pCounts->nWeaks, -1);
            if (n - 1 == 0)
                pCounts->DeleteThis();
        }
    }
    if (pItem)
        sub_000000014091C340(pItem);
}
