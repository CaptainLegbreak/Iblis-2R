struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

template <int N> struct Slots_140A1D740 : Slots_140A1D740<N - 1> { virtual void Slot(char (*)[N]); };
template <> struct Slots_140A1D740<0> {};
struct Part_140A1D740 : Slots_140A1D740<15>
{
    virtual const unsigned char* GetType();                 // slot 15
};
template <int N> struct More_140A1D740 : More_140A1D740<N - 1> { virtual void Slot2(char (*)[N]); };
template <> struct More_140A1D740<0> : Part_140A1D740 {};
struct Object_140A1D740 : More_140A1D740<107>
{
    virtual unsigned long long GetOwnerKey();               // slot 123
};

struct Node_140A1D740
{
    Node_140A1D740* pNext;                  // 0x00
    Object_140A1D740* pKey;                 // 0x08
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

struct Set_140A1D740
{
    unsigned long long nBuckets;            // 0x00
    Node_140A1D740** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    void Erase(Object_140A1D740* pKey)
    {
        if (!ppBuckets)
            return;
        Node_140A1D740** ppNode = &ppBuckets[HashKey((unsigned long long)pKey) & (nBuckets - 1)];
        for (Node_140A1D740* pNode = *ppNode; pNode && pKey != pNode->pKey; pNode = pNode->pNext)
            ppNode = &pNode->pNext;
        Node_140A1D740* pNode = *ppNode;
        if (pNode)
        {
            Node_140A1D740* pNext = pNode->pNext;
            sub_0000000140BB4BD0()->Free(pNode);
            *ppNode = pNext;
            --nCount;
        }
    }
};

struct Entry_140A1D740
{
    char pad000[0x1C8];
    Set_140A1D740 tObjects;                 // 0x1C8
};

struct IListener_140A1D740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void OnRemoved(Object_140A1D740* pObject);
};

struct Group_140A1D740
{
    IListener_140A1D740* pListener;         // 0x00
    char pad08[0x28];
};

struct Owner_140A1DA90
{
    char pad000[0xC8];
    Group_140A1D740 aGroups[1];             // 0xC8
};
void* sub_0000000140A1DA90(Owner_140A1DA90* pOwner, unsigned long long nKey, unsigned char nMap);   // 0x0000000140A1DA90

// Takes the object out of its owner's set and tells its type's listener.
// 0x0000000140A1D740
void sub_0000000140A1D740(Owner_140A1DA90* pOwner, Object_140A1D740* pObject)
{
    if (!pObject)
        return;
    unsigned long long nKey = pObject->GetOwnerKey();
    Entry_140A1D740* pEntry = (Entry_140A1D740*)sub_0000000140A1DA90(pOwner, nKey, *pObject->GetType());
    if (pEntry)
        pEntry->tObjects.Erase(pObject);
    pOwner->aGroups[*pObject->GetType()].pListener->OnRemoved(pObject);
}
