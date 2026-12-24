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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct IPayload_141318B20
{
    virtual void Destroy(int nFlags);
};
struct Payload_1412F4B00
{
    unsigned long long nValue;                  // 0x00
    void* aStorage[4];                          // 0x08

    Payload_1412F4B00() { for (int i = 0; i < 4; ++i) aStorage[i] = nullptr; nValue = 1; }
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
    Payload_1412F4B00& operator=(Payload_1412F4B00&& other);   // 0x000000014007BF60
    ~Payload_1412F4B00()
    {
        IPayload_141318B20* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    IPayload_141318B20* Get() { return (*(const unsigned char*)&nValue & 1) ? (IPayload_141318B20*)(nValue & ~1ull) : (IPayload_141318B20*)this; }
};
struct Value_141318B20
{
    Payload_1412F4B00 tCall;                    // 0x00
    String_14007A040 sText;                     // 0x28

    Value_141318B20() = default;
    Value_141318B20(const Payload_1412F4B00& t, const String_140C2E2D0& s) : tCall(t), sText(s) {}
    Value_141318B20& operator=(Value_141318B20&& t)
    {
        tCall = static_cast<Payload_1412F4B00&&>(t.tCall);
        sText.MoveFrom(t.sText);
        return *this;
    }
};

struct Pair_141318B20
{
    String_14007A040 sKey;                      // 0x00
    Value_141318B20 tValue;                            // 0x28

    __forceinline void CopyFrom(const String_140C2E2D0& t)
    {
        ::new (static_cast<void*>(&sKey)) String_14007A040(t);
        ::new (static_cast<void*>(&tValue)) Value_141318B20();
    }
};
struct Node_141318B20
{
    Node_141318B20* pNext;                             // 0x00
    Pair_141318B20 tPair;                              // 0x08
};
struct Map_141318B20
{
    unsigned long long nBuckets;                // 0x00
    Node_141318B20** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
static __forceinline Value_141318B20& Get_141318B20(Map_141318B20* pMap, const String_140C2E2D0& tKey)
{
    Node_141318B20** ppFirst = pMap->ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(pMap), pMap->nBuckets);
        ppFirst = pMap->ppBuckets;
    }
    unsigned long long nBucket = sub_000000014005F960(tKey.pData, tKey.nSize);
    nBucket &= pMap->nBuckets - 1;
    Node_141318B20** ppBucket = &ppFirst[nBucket];
    Node_141318B20* pNode = *reinterpret_cast<Node_141318B20**>(sub_0000000140064A60(nBucket, reinterpret_cast<Node_140C2E2D0**>(ppBucket), &tKey));
    if (!pNode)
    {
        pNode = static_cast<Node_141318B20*>(sub_0000000140B3AC60()->Allocate(sizeof(Node_141318B20), 16));
        pNode->pNext = *ppBucket;
        pNode->tPair.CopyFrom(tKey);
        *ppBucket = pNode;
        ++pMap->nSize;
        if (float(pMap->nSize) / float(pMap->nBuckets) > pMap->fMaxLoadFactor)
            sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(pMap), pMap->nBuckets * 2);
    }
    return pNode->tPair.tValue;
}

struct Owner_141318B20
{
    char unk0x000[0x178];
    Map_141318B20 tMap;                                // 0x178
};

// Keeps a callable and a text under a name.
// 0x0000000141318B20
void sub_0000000141318B20(Owner_141318B20* pOwner, const String_140C2E2D0& tName, const Payload_1412F4B00& tCall, const String_140C2E2D0& tText)
{
    Get_141318B20(&pOwner->tMap, tName) = Value_141318B20(tCall, tText);
}
