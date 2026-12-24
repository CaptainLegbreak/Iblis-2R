struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

template <int N> struct Slots_1409AAB30 : Slots_1409AAB30<N - 1> { virtual void Slot(char (*)[N]); };
template <> struct Slots_1409AAB30<0> {};
struct Part_1409AAB30 : Slots_1409AAB30<15>
{
    virtual const unsigned char* GetType();                 // slot 15
};
template <int N> struct More_1409AAB30 : More_1409AAB30<N - 1> { virtual void Slot2(char (*)[N]); };
template <> struct More_1409AAB30<0> : Part_1409AAB30 {};
struct Object_1409AAB30 : More_1409AAB30<107>
{
    virtual unsigned long long GetOwnerKey();               // slot 123
};

struct Node_1409AAB30
{
    Node_1409AAB30* pNext;                  // 0x00
    Object_1409AAB30* pKey;                 // 0x08
};

inline unsigned long long HashKey(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

struct Set_1409AAB30
{
    unsigned long long nBuckets;            // 0x00
    Node_1409AAB30** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    void Erase(Object_1409AAB30* pKey)
    {
        if (!ppBuckets)
            return;
        Node_1409AAB30** ppNode = &ppBuckets[HashKey((unsigned long long)pKey) & (nBuckets - 1)];
        for (Node_1409AAB30* pNode = *ppNode; pNode && pKey != pNode->pKey; pNode = pNode->pNext)
            ppNode = &pNode->pNext;
        Node_1409AAB30* pNode = *ppNode;
        if (pNode)
        {
            Node_1409AAB30* pNext = pNode->pNext;
            sub_0000000140B3AC60()->Free(pNode);
            *ppNode = pNext;
            --nCount;
        }
    }
};

struct Entry_1409AAB30
{
    char pad000[0x1C8];
    Set_1409AAB30 tObjects;                 // 0x1C8
};

struct IListener_1409AAB30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void OnRemoved(Object_1409AAB30* pObject);
};

struct Group_1409AAB30
{
    IListener_1409AAB30* pListener;         // 0x00
    char pad08[0x28];
};

struct Owner_1409AAE80
{
    char pad000[0xC8];
    Group_1409AAB30 aGroups[1];             // 0xC8
};
void* sub_00000001409AAE80(Owner_1409AAE80* pOwner, unsigned long long nKey, unsigned char nMap);   // 0x00000001409AAE80

// Takes the object out of its owner's set and tells its type's listener.
// 0x00000001409AAB30
void sub_00000001409AAB30(Owner_1409AAE80* pOwner, Object_1409AAB30* pObject)
{
    if (!pObject)
        return;
    unsigned long long nKey = pObject->GetOwnerKey();
    Entry_1409AAB30* pEntry = (Entry_1409AAB30*)sub_00000001409AAE80(pOwner, nKey, *pObject->GetType());
    if (pEntry)
        pEntry->tObjects.Erase(pObject);
    pOwner->aGroups[*pObject->GetType()].pListener->OnRemoved(pObject);
}
