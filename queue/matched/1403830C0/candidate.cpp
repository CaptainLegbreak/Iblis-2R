// iblis: std:c++17
struct D2StatListStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
};
struct D2GameStrc
{
    char unk0x000[0x170];
    int dwGameFrame;                        // 0x170
};
struct StatList;
void sub_00000001403829D0(unsigned char nVersion, D2UnitStrc* pPlayer, void* pUnused, StatList* pStatList);   // 0x00000001403829D0
struct D2StatListStrc
{
    char unk0x00[0x80];
    void* pfnRemove;                        // 0x80
};
struct Node_140383220
{
    Node_140383220* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};
inline unsigned long long Hash_140383220(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}
struct Map_140383220
{
    unsigned long long nBucketCount;        // 0x00
    Node_140383220** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    void** sub_0000000140383220(const unsigned long long& nKeyRef);   // 0x0000000140383220
    Node_140383220* Find(const unsigned long long& nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        for (Node_140383220* pNode = ppBuckets[Hash_140383220(nKey) & (nBucketCount - 1)]; pNode; pNode = pNode->pNext)
        {
            if (nKey == pNode->nKey)
                return pNode;
        }
        return nullptr;
    }
};
D2StatListStrc* FOG_AllocPool(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwUnitId;
}
template <class T> inline T Min(T a, T b) { return b < a ? b : a; }

struct Lambda_1403830C0
{
    Map_140383220& tLists;                  // 0x00
    D2GameStrc*& pGame;                     // 0x08
    D2UnitStrc*& pUnit;                     // 0x10

    D2StatListStrc* operator()(unsigned long long nSeconds) const;
};

// The unit's stat list that ends in so many seconds: the one that is there, or a new one with a timer to end it.
// 0x00000001403830C0
D2StatListStrc* Lambda_1403830C0::operator()(unsigned long long nSeconds) const
{
    if (!tLists.Find(nSeconds))
    {
        const unsigned int nExpire = (unsigned int)Min<unsigned long long>(pGame->dwGameFrame + nSeconds * 25, 0x7FFFFFFF);
        D2StatListStrc* pList = FOG_AllocPool(2, nExpire, UNITS_GetUnitType(pUnit), UNITS_GetUnitId(pUnit));
        if (pList)
        {
            *tLists.sub_0000000140383220(nSeconds) = pList;
            Merge(pUnit, pList, 1);
            pList->pfnRemove = (void*)sub_00000001403829D0;
            EVENT_ScheduleTimer(pGame, pUnit, 12, nExpire, nullptr, 0, 0, 0);
        }
    }
    return (D2StatListStrc*)*tLists.sub_0000000140383220(nSeconds);
}
