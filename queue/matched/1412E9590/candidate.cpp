// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_140C2E2D0
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct String_14007A040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                           // 0x18

    String_14007A040() { nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; pData[0] = 0; }
    String_14007A040(const String_140C2E2D0& t) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), t.pData, t.nSize); }
    ~String_14007A040()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Node_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70

struct Value_1412E9590
{
    int nType;                                  // 0x00
    String_14007A040 sText;                     // 0x08
    int nValue = 0;                             // 0x30
    short nPort = 0;                            // 0x34

    void Set(int t, int n, short p) { nType = t; nValue = n; nPort = p; }

    Value_1412E9590& operator=(Value_1412E9590&& t)
    {
        nType = t.nType;
        sText.MoveFrom(t.sText);
        nValue = t.nValue;
        nPort = t.nPort;
        return *this;
    }
};

struct Pair_1412E9590
{
    String_14007A040 sKey;                      // 0x00
    Value_1412E9590 tValue;                            // 0x28

    __forceinline void CopyFrom(const String_140C2E2D0& t)
    {
        ::new (static_cast<void*>(&sKey)) String_14007A040(t);
        ::new (static_cast<void*>(&tValue)) Value_1412E9590();
    }
};
struct Node_1412E9590
{
    Node_1412E9590* pNext;                             // 0x00
    Pair_1412E9590 tPair;                              // 0x08
};
struct Map_1412E9590
{
    unsigned long long nBuckets;                // 0x00
    Node_1412E9590** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
static __forceinline Value_1412E9590& Get_1412E9590(Map_1412E9590* pMap, const String_140C2E2D0& tKey)
{
    Node_1412E9590** ppFirst = pMap->ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(pMap), pMap->nBuckets);
        ppFirst = pMap->ppBuckets;
    }
    unsigned long long nBucket = sub_000000014005F960(tKey.pData, tKey.nSize);
    nBucket &= pMap->nBuckets - 1;
    Node_1412E9590** ppBucket = &ppFirst[nBucket];
    Node_1412E9590* pNode = *reinterpret_cast<Node_1412E9590**>(sub_0000000140064A60(nBucket, reinterpret_cast<Node_140C2E2D0**>(ppBucket), &tKey));
    if (!pNode)
    {
        pNode = static_cast<Node_1412E9590*>(sub_0000000140B3AC60()->Allocate(sizeof(Node_1412E9590), 16));
        pNode->pNext = *ppBucket;
        pNode->tPair.CopyFrom(tKey);
        *ppBucket = pNode;
        ++pMap->nSize;
        if (float(pMap->nSize) / float(pMap->nBuckets) > pMap->fMaxLoadFactor)
            sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(pMap), pMap->nBuckets * 2);
    }
    return pNode->tPair.tValue;
}

struct Owner_1412E9590
{
    char unk0x00[0x10];
    Map_1412E9590 tMap;                                // 0x10
};

// Keeps an address and a port under a name; without a port it does nothing.
// 0x00000001412E9590
void sub_00000001412E9590(Owner_1412E9590* pOwner, const String_140C2E2D0& tName, int nValue, short nPort)
{
    if (nPort)
    {
        Value_1412E9590 tNew;
        tNew.Set(2, nValue, nPort);
        Get_1412E9590(&pOwner->tMap, tName) = static_cast<Value_1412E9590&&>(tNew);
    }
}
