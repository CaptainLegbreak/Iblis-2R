extern "C" int __cdecl toupper(int nChar);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pObject, char const* pData, unsigned long long nSize);   // 0x000000014005CDA0
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

// A string with a 16-byte inline buffer; a negative capacity marks storage it does not own.
struct String_14013F6E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    String_14013F6E0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), reinterpret_cast<char const*>(pText), nLength);
    }
    // non-original: the destructor takes the data pointer kept from before the find, as LTCG knew the find leaves it alone
    void Destroy(char* p)
    {
        if (nCapacity >= 0)
            sub_0000000140BB4BD0()->Free(p);
    }
};

struct Node_14013F6E0
{
    Node_14013F6E0* pNext;                  // 0x00
    String_14013F6E0 tKey;                  // 0x08
    char tValue[1];                         // 0x30
};

struct Map_14013F6E0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14013F6E0** ppBuckets;             // 0x08
};

// The value for a name, looked up upper-cased in a string-keyed map; null when absent.
// 0x000000014013F6E0
void* sub_000000014013F6E0(Map_14013F6E0* pMap, const String_140CA9E50* pName)
{
    Node_14013F6E0* pNode;
    {
    String_14013F6E0 tKey(g_00000001415F6C40, 0);
    reinterpret_cast<String_140035890*>(&tKey)->assign(pName->pData, pName->nSize);
    char* pEnd = tKey.pData + tKey.nSize;
    for (char* p = tKey.pData; p != pEnd; ++p)
        *p = (char)toupper(*p);
    char* pData = tKey.pData;
    Node_14013F6E0** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        pNode = nullptr;
    else
    {
        unsigned long long nHash = sub_0000000140064860(pData, tKey.nSize);
        unsigned long long nMask = pMap->nBucketCount - 1;
        nHash = nHash & nMask;
        Node_14013F6E0** ppBucket = &ppBuckets[nHash];
        // non-original: argument 0 is dropped by LTCG (the callee never reads it); passing the mask leaves rcx as the original has it
        pNode = *reinterpret_cast<Node_14013F6E0**>(sub_0000000140069FB0(nHash, reinterpret_cast<Node_140CA9E50**>(ppBucket),
                                                                          reinterpret_cast<const String_140CA9E50*>(&tKey)));
    }
    tKey.Destroy(pData);
    }
    return pNode ? pNode->tValue : nullptr;
}
