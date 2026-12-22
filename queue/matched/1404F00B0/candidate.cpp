struct Node_1404F00B0
{
    Node_1404F00B0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    int nState;                                 // 0x10
};

struct Map_1404F00B0
{
    unsigned long long nBuckets;                // 0x00
    Node_1404F00B0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1404F00B0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1404F00B0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1404F00B0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct State_1404EE360
{
    char pad00[0x14];
    int n14;
    char pad18[8];
    void* p20;
};
void sub_00000001404EE360(State_1404EE360* pObject);   // 0x00000001404EE360

// The second base of the object, eight bytes into it.
struct Listener_1404F00B0
{
    void* pVtbl;                                // 0x00
    char pad08[4];
    int nMode;                                  // 0x0C
    char pad10[8];
    void* pPending;                             // 0x18
    char pad20[0x18];
    Map_1404F00B0 tMap;                         // 0x38
};

inline void TryStart(State_1404EE360* pObject)
{
    if (pObject->n14 == 2 && !pObject->p20)
        sub_00000001404EE360(pObject);
}

// When the key's entry is in state 1, the object is in mode 2 and nothing is pending, starts 0x1404EE360 on the object.
// 0x00000001404F00B0
void sub_00000001404F00B0(Listener_1404F00B0* pThis, unsigned long long nKey)
{
    const Node_1404F00B0* pNode = pThis->tMap.Find(nKey);
    if (!pNode || pNode->nState != 1)
        return;
    State_1404EE360* pObject = reinterpret_cast<State_1404EE360*>(reinterpret_cast<char*>(pThis) - 8);
    if (pObject->n14 == 2 && !pThis->pPending)
        sub_00000001404EE360(pObject);
}
