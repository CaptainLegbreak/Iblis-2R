struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Node_1412867C0
{
    Node_1412867C0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
};

struct Owner_1412867C0
{
    char a00[0x20];
    unsigned long long nBuckets;            // 0x20
    Node_1412867C0** ppBuckets;             // 0x28
    unsigned long long nSize;               // 0x30
};

// Removes the entry for the key from the owner's hash map, if it is there.
// 0x00000001412867C0
void sub_00000001412867C0(Owner_1412867C0* pThis, unsigned long long nKey)
{
    Node_1412867C0** ppBuckets = pThis->ppBuckets;
    if (ppBuckets)
    {
        unsigned long long nHash = nKey;
        nHash ^= nHash >> 33;
        nHash *= 0xff51afd7ed558ccdull;
        nHash ^= nHash >> 33;
        nHash *= 0xc4ceb9fe1a85ec53ull;
        nHash ^= nHash >> 33;
        Node_1412867C0** ppLink = &ppBuckets[nHash & (pThis->nBuckets - 1)];
        Node_1412867C0* pNode = *ppLink;
        while (pNode)
        {
            if (nKey == pNode->nKey)
                break;
            ppLink = &pNode->pNext;
            pNode = *ppLink;
        }
        Node_1412867C0* pFound = *ppLink;
        if (pFound)
        {
            Node_1412867C0* pNext = pFound->pNext;
            sub_0000000140B3AC60()->Free(pFound);
            *ppLink = pNext;
            --pThis->nSize;
        }
    }
}
