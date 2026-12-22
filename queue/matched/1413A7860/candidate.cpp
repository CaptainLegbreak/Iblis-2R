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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct IPayload_1413A7860
{
    virtual void Destroy(int nFlags);
};
struct Payload_1413832F0
{
    unsigned long long nValue;                  // 0x00
    void* aStorage[4];                          // 0x08

    Payload_1413832F0() { for (int i = 0; i < 4; ++i) aStorage[i] = nullptr; nValue = 1; }
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
    Payload_1413832F0& operator=(Payload_1413832F0&& other);   // 0x000000014008B000
    ~Payload_1413832F0()
    {
        IPayload_1413A7860* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    IPayload_1413A7860* Get() { return (*(const unsigned char*)&nValue & 1) ? (IPayload_1413A7860*)(nValue & ~1ull) : (IPayload_1413A7860*)this; }
};
struct Value_1413A7860
{
    Payload_1413832F0 tCall;                    // 0x00
    String_140088E90 sText;                     // 0x28

    Value_1413A7860() = default;
    Value_1413A7860(const Payload_1413832F0& t, const String_140CA9E50& s) : tCall(t), sText(s) {}
    Value_1413A7860& operator=(Value_1413A7860&& t)
    {
        tCall = static_cast<Payload_1413832F0&&>(t.tCall);
        sText.MoveFrom(t.sText);
        return *this;
    }
};

struct Pair_1413A7860
{
    String_140088E90 sKey;                      // 0x00
    Value_1413A7860 tValue;                            // 0x28

    __forceinline void CopyFrom(const String_140CA9E50& t)
    {
        ::new (static_cast<void*>(&sKey)) String_140088E90(t);
        ::new (static_cast<void*>(&tValue)) Value_1413A7860();
    }
};
struct Node_1413A7860
{
    Node_1413A7860* pNext;                             // 0x00
    Pair_1413A7860 tPair;                              // 0x08
};
struct Map_1413A7860
{
    unsigned long long nBuckets;                // 0x00
    Node_1413A7860** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
static __forceinline Value_1413A7860& Get_1413A7860(Map_1413A7860* pMap, const String_140CA9E50& tKey)
{
    Node_1413A7860** ppFirst = pMap->ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(pMap), pMap->nBuckets);
        ppFirst = pMap->ppBuckets;
    }
    unsigned long long nBucket = sub_0000000140064860(tKey.pData, tKey.nSize);
    nBucket &= pMap->nBuckets - 1;
    Node_1413A7860** ppBucket = &ppFirst[nBucket];
    Node_1413A7860* pNode = *reinterpret_cast<Node_1413A7860**>(sub_0000000140069FB0(nBucket, reinterpret_cast<Node_140CA9E50**>(ppBucket), &tKey));
    if (!pNode)
    {
        pNode = static_cast<Node_1413A7860*>(sub_0000000140BB4BD0()->Allocate(sizeof(Node_1413A7860), 16));
        pNode->pNext = *ppBucket;
        pNode->tPair.CopyFrom(tKey);
        *ppBucket = pNode;
        ++pMap->nSize;
        if (float(pMap->nSize) / float(pMap->nBuckets) > pMap->fMaxLoadFactor)
            sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(pMap), pMap->nBuckets * 2);
    }
    return pNode->tPair.tValue;
}

struct Owner_1413A7860
{
    char unk0x000[0x178];
    Map_1413A7860 tMap;                                // 0x178
};

// Keeps a callable and a text under a name.
// 0x00000001413A7860
void sub_00000001413A7860(Owner_1413A7860* pOwner, const String_140CA9E50& tName, const Payload_1413832F0& tCall, const String_140CA9E50& tText)
{
    Get_1413A7860(&pOwner->tMap, tName) = Value_1413A7860(tCall, tText);
}
