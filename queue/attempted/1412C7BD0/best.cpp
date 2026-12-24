struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Handle_1412C7BD0
{
    int nValue;
};
struct Value_1412C7BD0
{
    Handle_1412C7BD0 tFirst;
    Handle_1412C7BD0 tSecond;
    Value_1412C7BD0(const Value_1412C7BD0& o) : tFirst(o.tFirst), tSecond(o.tSecond) {}
};

struct Id_1412C7BD0
{
    int nType;
    int nSub;
};

struct Event_1412C7BD0
{
    Id_1412C7BD0 tId;                       // 0x00
    unsigned long long nKey;                // 0x08
    unsigned long long nExtra;              // 0x10
};

struct Node_1412C7BD0
{
    Node_1412C7BD0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_1412C7BD0 tValue;                 // 0x10
};

inline unsigned long long Hash_1412C7BD0(unsigned long long h)
{
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdull;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ull;
    h ^= h >> 33;
    return h;
}

struct Map_1412C7BD0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1412C7BD0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
};

struct Sink_1412C7BD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Notify(Handle_1412C7BD0 tFirst, Handle_1412C7BD0 tSecond, unsigned long long nHandle, bool bActive, bool bSpecial);
};

struct Object_1412C7BD0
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
    virtual void Remove(Handle_1412C7BD0 tFirst, Handle_1412C7BD0 tSecond, Id_1412C7BD0 tId, unsigned long long nKey, unsigned long long nExtra, bool bFlag);

    char unk008[0x10];
    Sink_1412C7BD0* pSink;                  // 0x18
    char unk020[0x70];
    Map_1412C7BD0 tMap;                     // 0x90

    void sub_00000001412C7BD0(const Event_1412C7BD0* pEvent);
};

// 0x00000001412C7BD0
void Object_1412C7BD0::sub_00000001412C7BD0(const Event_1412C7BD0* pEvent)
{
    if (!IsActive())
        return;
    Map_1412C7BD0* pMap = &tMap;
    if (!pMap->ppBuckets)
        return;
    unsigned long long nKey = pEvent->nKey;
    Node_1412C7BD0** ppBucket = &pMap->ppBuckets[Hash_1412C7BD0(nKey) & (pMap->nBucketCount - 1)];
    Node_1412C7BD0** ppLink = ppBucket;
    for (Node_1412C7BD0* p = *ppBucket; p; p = p->pNext)
    {
        if (nKey == p->nKey)
            break;
        ppLink = &p->pNext;
    }
    Node_1412C7BD0* pNode = *ppLink;
    if (!pNode)
        return;
    Value_1412C7BD0 tValue = pNode->tValue;
    Remove(tValue.tFirst, tValue.tSecond, pEvent->tId, nKey, pEvent->nExtra, false);
    bool bSpecial = pEvent->tId.nType == 6 && pEvent->tId.nSub == 8;
    bool bActive = pEvent->tId.nType != 0 || pEvent->tId.nSub != 0;
    pSink->Notify(tValue.tFirst, tValue.tSecond, (unsigned long long)this ^ pEvent->nKey, bActive, bSpecial);
    for (Node_1412C7BD0** pp = ppBucket; *pp; pp = &(*pp)->pNext)
    {
        Node_1412C7BD0* p = *pp;
        if (p == pNode)
        {
            Node_1412C7BD0* pNext = p->pNext;
            sub_0000000140B3AC60()->Free(p);
            *pp = pNext;
            --pMap->nSize;
            break;
        }
    }
}
