// Finds the value stored under one type's key (the global below) in a power-of-two bucketed hash map keyed by a
// 64-bit id, hashed with MurmurHash3's fmix64. The key is taken to be present: running off the chain is not handled.
struct HashNode_140B8A1E0
{
    HashNode_140B8A1E0* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

struct HashMap_140B8A1E0
{
    char aUnknown00[0x38];
    unsigned long long nBuckets;            // 0x38
    HashNode_140B8A1E0** ppBuckets;         // 0x40
};

extern unsigned long long g_00000001418AEB48;   // 0x00000001418AEB48

inline unsigned long long HashKey_140B8A1E0(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Object_140B8A1E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Run();                     // +0x28
};
struct Service_140B8A1E0
{
    char aUnk00[0x48];
    Object_140B8A1E0* pObject;              // 0x48
    int nState;                             // 0x50
};
struct Owner_140B8A1E0
{
    char aUnk00[0x508590];
    HashMap_140B8A1E0* pMap;
};
__forceinline void* Find_140B8A1E0(const HashMap_140B8A1E0* pMap)
{
    const unsigned long long nKey = g_00000001418AEB48;
    HashNode_140B8A1E0* pNode = pMap->ppBuckets[HashKey_140B8A1E0(nKey) & (pMap->nBuckets - 1)];
    while (pNode)
    {
        if (nKey == pNode->nKey)
            return pNode->pValue;
        pNode = pNode->pNext;
    }
    __assume(0);
}
// Runs the service's object when the service is there and in state 8.
// 0x0000000140B8A1E0
void sub_0000000140B8A1E0()
{
    const HashMap_140B8A1E0* pMap = ((Owner_140B8A1E0*)sub_0000000140B8B7B0())->pMap;
    if (pMap)
    {
        Service_140B8A1E0* pService = (Service_140B8A1E0*)Find_140B8A1E0(pMap);
        if (pService->nState == 8)
            pService->pObject->Run();
    }
}
