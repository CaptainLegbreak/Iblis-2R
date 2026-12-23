// Spawns a monster, builds the set of its style entries and hands a copy of it on, then finishes the monster's setup.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct HashNode_1403DB9C0
{
    HashNode_1403DB9C0* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
};

struct HashSet_1403DB9C0
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_1403DB9C0** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// iblis: differs the same object, seen through the types this unit names
void sub_0000000140097460_Rehash(HashSet_1403DB9C0* pMap, unsigned long long nRequested);   // 0x0000000140097460
// iblis: differs the same object, seen through the types this unit names
void Member_140079D20(HashSet_1403DB9C0* pTable);   // 0x0000000140085E30
// iblis: differs the same object, seen through the types this unit names
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnitArg);   // 0x0000000140377340
D2UnitStrc* sub_00000001403D49D0(D2GameStrc* pGame, int nClassId, D2ActiveRoomStrc* pRoom, int nArg4, int nArg5, int nArg6, int nArg7, short nArg8);   // 0x00000001403D49D0
void sub_00000001403D3890(D2GameStrc* pGame, D2UnitStrc* pUnit, HashSet_1403DB9C0* pSet);   // 0x00000001403D3890
void sub_00000001403D4020(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg3, int nArg4, int nArg5, HashSet_1403DB9C0* pSet);   // 0x00000001403D4020
void sub_00000001403D4B30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, D2UnitStrc* pMonster, int nArg5, int nArg6, short nArg7);   // 0x00000001403D4B30
void sub_00000001403D7330(D2UnitStrc* pUnit);   // 0x00000001403D7330
void sub_00000001403D7400(D2UnitStrc* pUnit);   // 0x00000001403D7400

// The copy constructor (as the verified 0x1400979E0) is inlined: same bucket count, size and load factor, each chain
// copied node by node into the same bucket.
static __forceinline void HashSet_Copy(HashSet_1403DB9C0* pThis, const HashSet_1403DB9C0* pOther)
{
    unsigned long long nBuckets = pOther->nBucketCount;
    pThis->nBucketCount = nBuckets;
    pThis->nSize = pOther->nSize;
    pThis->ppBuckets = nullptr;
    pThis->fMaxLoadFactor = pOther->fMaxLoadFactor;
    sub_0000000140097460_Rehash(pThis, nBuckets);
    if (HashNode_1403DB9C0** ppOld = pOther->ppBuckets)
    {
        unsigned long long n = pThis->nBucketCount;
        if (n)
        {
            const long long nOffset = (char*)pThis->ppBuckets - (char*)ppOld;
            do
            {
                HashNode_1403DB9C0** ppDst = (HashNode_1403DB9C0**)((char*)ppOld + nOffset);
                for (HashNode_1403DB9C0* pNode = *ppOld; pNode; pNode = pNode->pNext)
                {
                    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
                    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
                    HashNode_1403DB9C0* pCopy = static_cast<HashNode_1403DB9C0*>(pfAlloc(pAllocator, sizeof(HashNode_1403DB9C0), 16));
                    pCopy->pNext = *ppDst;
                    pCopy->nKey = pNode->nKey;
                    *ppDst = pCopy;
                }
                ++ppOld;
            }
            while (--n);
        }
    }
}

// 0x00000001403DB9C0
D2UnitStrc* sub_00000001403DB9C0(D2GameStrc* pGame, int nClassId, D2ActiveRoomStrc* pRoom, int nArg4, int nArg5, int nArg6, int nArg7, int nArg8, short nArg9)
{
    D2UnitStrc* pMonster = sub_00000001403D49D0(pGame, nClassId, pRoom, 0, 0, nArg4, 1, nArg9);
    if (!pMonster)
    {
        return nullptr;
    }

    Style_140377340 tStyle = sub_0000000140377340(pGame, pMonster);
    HashSet_1403DB9C0 tSet;
    tSet.nBucketCount = 8;
    tSet.ppBuckets = nullptr;
    tSet.nSize = 0;
    tSet.fMaxLoadFactor = 1.0f;
    sub_00000001403D3890(pGame, pMonster, &tSet);

    HashSet_1403DB9C0 tCopy;
    HashSet_Copy(&tCopy, &tSet);
    const int nLevel = tStyle.nFirst + 1;
    sub_00000001403D4020(pGame, pMonster, nArg5, nLevel, nLevel, &tCopy);
    sub_00000001403D4B30(pGame, pMonster, pRoom, pMonster, 3, 6, nArg9);
    sub_00000001403D7330(pMonster);
    sub_00000001403D7400(pMonster);
    Member_140079D20(&tSet);
    return pMonster;
}
