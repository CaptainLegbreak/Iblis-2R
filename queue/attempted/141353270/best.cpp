struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Handle_141353270
{
    int nValue;
};
struct Value_141353270
{
    Handle_141353270 tFirst;
    Handle_141353270 tSecond;
    Value_141353270(const Value_141353270& o) : tFirst(o.tFirst), tSecond(o.tSecond) {}
};

struct Id_141353270
{
    int nType;
    int nSub;
};

struct Event_141353270
{
    Id_141353270 tId;                       // 0x00
    unsigned long long nKey;                // 0x08
    unsigned long long nExtra;              // 0x10
};

struct Node_141353270
{
    Node_141353270* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_141353270 tValue;                 // 0x10
};

inline unsigned long long Hash_141353270(unsigned long long h)
{
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdull;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ull;
    h ^= h >> 33;
    return h;
}

struct Map_141353270
{
    unsigned long long nBucketCount;        // 0x00
    Node_141353270** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
};

struct Sink_141353270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Notify(Handle_141353270 tFirst, Handle_141353270 tSecond, unsigned long long nHandle, bool bActive, bool bSpecial);
};

struct Object_141353270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual bool IsActive();
    virtual void Slot18();
    virtual void Remove(Handle_141353270 tFirst, Handle_141353270 tSecond, Id_141353270 tId, unsigned long long nKey, unsigned long long nExtra, bool bFlag);

    char unk008[0x10];
    Sink_141353270* pSink;                  // 0x18
    char unk020[0x70];
    Map_141353270 tMap;                     // 0x90

    void sub_0000000141353270(const Event_141353270* pEvent);
};

// 0x0000000141353270
void Object_141353270::sub_0000000141353270(const Event_141353270* pEvent)
{
    if (!IsActive())
        return;
    Map_141353270* pMap = &tMap;
    if (!pMap->ppBuckets)
        return;
    unsigned long long nKey = pEvent->nKey;
    Node_141353270** ppBucket = &pMap->ppBuckets[Hash_141353270(nKey) & (pMap->nBucketCount - 1)];
    Node_141353270** ppLink = ppBucket;
    for (Node_141353270* p = *ppBucket; p; p = p->pNext)
    {
        if (nKey == p->nKey)
            break;
        ppLink = &p->pNext;
    }
    Node_141353270* pNode = *ppLink;
    if (!pNode)
        return;
    Value_141353270 tValue = pNode->tValue;
    Remove(tValue.tFirst, tValue.tSecond, pEvent->tId, nKey, pEvent->nExtra, false);
    bool bSpecial = pEvent->tId.nType == 6 && pEvent->tId.nSub == 8;
    bool bActive = pEvent->tId.nType != 0 || pEvent->tId.nSub != 0;
    pSink->Notify(tValue.tFirst, tValue.tSecond, (unsigned long long)this ^ pEvent->nKey, bActive, bSpecial);
    for (Node_141353270** pp = ppBucket; *pp; pp = &(*pp)->pNext)
    {
        Node_141353270* p = *pp;
        if (p == pNode)
        {
            Node_141353270* pNext = p->pNext;
            sub_0000000140BB4BD0()->Free(p);
            *pp = pNext;
            --pMap->nSize;
            break;
        }
    }
}
