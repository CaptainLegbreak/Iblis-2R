// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
     __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
__forceinline void Move(String_1400357E0& t, const String_1400357E0& tFrom) { reinterpret_cast<String_14007A040&>(t).MoveFrom(reinterpret_cast<String_14007A040&>(const_cast<String_1400357E0&>(tFrom))); }
struct sub_00000001404CB310_Node
{
    sub_00000001404CB310_Node* pNext;           // 0x00
    void* pKey;                                 // 0x08
};
__declspec(noalias) sub_00000001404CB310_Node* sub_00000001404CB310(void* pThis, sub_00000001404CB310_Node* pHead, void** ppKey);   // 0x00000001404CB310
struct Node_14146A650
{
    Node_14146A650* pNext;                      // 0x00
    String_1400357E0 tKey;                      // 0x08
    const char* pValue;                         // 0x30
    unsigned long long nValue;                  // 0x38
};
struct Iterator_14146A650
{
    Node_14146A650* pNode;                      // 0x00
    void* pBucket;                              // 0x08
    void* pEnd;                                 // 0x10

    __forceinline Iterator_14146A650(Node_14146A650* p, void* a, void* b) : pBucket(a), pEnd(b), pNode(p) {}
};
__forceinline int Upper(char c) { return static_cast<unsigned char>(c - 'a') <= 25 ? c - 0x20 : c; }
// Mixes one more number into a hash, with MurmurHash3's last step.
__forceinline unsigned long long Mix(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xFF51AFD7ED558CCDull;
    n ^= n >> 33;
    n *= 0xC4CEB9FE1A85EC53ull;
    n ^= n >> 33;
    return n;
}
__forceinline unsigned long long Hash(const String_1400357E0& tKey)
{
    unsigned long long nHash = 0;
    for (const char* p = tKey.pData, * const pEnd = p + tKey.nSize; p != pEnd; ++p)
        nHash = Mix(nHash ^ static_cast<unsigned int>(Upper(*p)));
    return nHash;
}
// The reply's headers by name, whatever the case.
struct Headers
{
    unsigned long long nBuckets;                // 0x00
    Node_14146A650** ppBuckets;                 // 0x08

    __forceinline Iterator_14146A650 End() const { return Iterator_14146A650(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets); }
    Iterator_14146A650 Find(const String_1400357E0& tKey);
};
// 0x000000014146A650
Iterator_14146A650 Headers::Find(const String_1400357E0& tKey)
{
    Headers t;
    const Headers& r = t;
    t.ppBuckets = ppBuckets;
    if (!r.ppBuckets)
        return End();
    const unsigned long long nHash = Hash(tKey);
    t.nBuckets = nBuckets;
    Node_14146A650** ppBucket = &r.ppBuckets[nHash & (r.nBuckets - 1)];
    Node_14146A650* const pNode = reinterpret_cast<Node_14146A650*>(sub_00000001404CB310(nullptr, reinterpret_cast<sub_00000001404CB310_Node*>(ppBucket), reinterpret_cast<void**>(const_cast<String_1400357E0*>(&tKey)))->pNext);
    if (!pNode)
        return r.End();
    return Iterator_14146A650(pNode, ppBucket, r.ppBuckets + r.nBuckets);
}
