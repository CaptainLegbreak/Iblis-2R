extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_1413AC210
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Body_1413AC210
{
    char aUnk000[0x110];
    void* pWeak;                            // 0x110
    RefCount_1413AC210* pWeakCount;         // 0x118
    void* pShared;                          // 0x120
    RefCount_1413AC210* pSharedCount;       // 0x128
};

struct Owner_1413AC210
{
    char aUnk00[0x10];
    Body_1413AC210 tBody;                   // 0x10
};

void sub_00000001413A3140(Body_1413AC210* pBody);   // 0x00000001413A3140

// Drops the body's shared and weak references, then destroys the rest of the body.
// 0x00000001413AC210
void sub_00000001413AC210(Owner_1413AC210* pOwner)
{
    Body_1413AC210* pBody = &pOwner->tBody;
    RefCount_1413AC210* pShared = pBody->pSharedCount;
    if (pShared && _InterlockedExchangeAdd(&pShared->nUses, -1) == 1)
    {
        pShared->Destroy();
        if (_InterlockedExchangeAdd(&pShared->nWeaks, -1) == 1)
            pShared->DeleteThis();
    }
    RefCount_1413AC210* pWeak = pBody->pWeakCount;
    if (pWeak)
    {
        long nWeaks = _InterlockedExchangeAdd(&pWeak->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pWeak->DeleteThis();
    }
    sub_00000001413A3140(pBody);
}
