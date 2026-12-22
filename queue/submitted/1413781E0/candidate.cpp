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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140CA9E50
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct String_140088E90
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                           // 0x18

    String_140088E90() { nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; pData[0] = 0; }
    String_140088E90(const String_140CA9E50& t) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), t.pData, t.nSize); }
    ~String_140088E90()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pMap, unsigned long long nRequested);   // 0x0000000140086D30

struct Value_1413781E0
{
    int nType;                                  // 0x00
    String_140088E90 sText;                     // 0x08
    int nValue = 0;                             // 0x30
    short nPort = 0;                            // 0x34

    void Set(int t, int n, short p) { nType = t; nValue = n; nPort = p; }

    Value_1413781E0& operator=(Value_1413781E0&& t)
    {
        nType = t.nType;
        sText.MoveFrom(t.sText);
        nValue = t.nValue;
        nPort = t.nPort;
        return *this;
    }
};

struct Pair_1413781E0
{
    String_140088E90 sKey;                      // 0x00
    Value_1413781E0 tValue;                            // 0x28

    __forceinline void CopyFrom(const String_140CA9E50& t)
    {
        ::new (static_cast<void*>(&sKey)) String_140088E90(t);
        ::new (static_cast<void*>(&tValue)) Value_1413781E0();
    }
};
struct Node_1413781E0
{
    Node_1413781E0* pNext;                             // 0x00
    Pair_1413781E0 tPair;                              // 0x08
};
struct Map_1413781E0
{
    unsigned long long nBuckets;                // 0x00
    Node_1413781E0** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
static __forceinline Value_1413781E0& Get_1413781E0(Map_1413781E0* pMap, const String_140CA9E50& tKey)
{
    Node_1413781E0** ppFirst = pMap->ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(pMap), pMap->nBuckets);
        ppFirst = pMap->ppBuckets;
    }
    unsigned long long nBucket = sub_0000000140064860(tKey.pData, tKey.nSize);
    nBucket &= pMap->nBuckets - 1;
    Node_1413781E0** ppBucket = &ppFirst[nBucket];
    Node_1413781E0* pNode = *reinterpret_cast<Node_1413781E0**>(sub_0000000140069FB0(nBucket, reinterpret_cast<Node_140CA9E50**>(ppBucket), &tKey));
    if (!pNode)
    {
        pNode = static_cast<Node_1413781E0*>(sub_0000000140BB4BD0()->Allocate(sizeof(Node_1413781E0), 16));
        pNode->pNext = *ppBucket;
        pNode->tPair.CopyFrom(tKey);
        *ppBucket = pNode;
        ++pMap->nSize;
        if (float(pMap->nSize) / float(pMap->nBuckets) > pMap->fMaxLoadFactor)
            sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(pMap), pMap->nBuckets * 2);
    }
    return pNode->tPair.tValue;
}

struct Owner_1413781E0
{
    char unk0x00[0x10];
    Map_1413781E0 tMap;                                // 0x10
};

// Keeps an address and a port under a name; without a port it does nothing.
// 0x00000001413781E0
void sub_00000001413781E0(Owner_1413781E0* pOwner, const String_140CA9E50& tName, int nValue, short nPort)
{
    if (nPort)
    {
        Value_1413781E0 tNew;
        tNew.Set(2, nValue, nPort);
        Get_1413781E0(&pOwner->tMap, tName) = static_cast<Value_1413781E0&&>(tNew);
    }
}
