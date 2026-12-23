// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

unsigned long long sub_0000000140064860(const void* pKey, unsigned long long nKeyLength);   // 0x0000000140064860
struct Node_140CA9E50;
struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
// A name to look up. Its text stays where it is, which the link knew of the functions that look at it, so the pointer is read once.
struct LookupKey
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: inline storage
    char aBuffer[16];                       // 0x18

    __forceinline LookupKey(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline void Free(char* pOld)
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140BB4BD0()->Free(pOld);
    }
};
// The texts a service came with, by their names.
struct Properties
{
    struct Node
    {
        Node* pNext;                        // 0x00
        Text_1413A0190 tName;               // 0x08
        Text_1413A0190 tValue;              // 0x30
    };
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08

    __forceinline const Node* Find(const char* szName, unsigned long long nLength) const
    {
        LookupKey tKey(szName, nLength);
        char* const pText = tKey.pData;
        const Node* const pNode = FindNode(tKey, pText);
        tKey.Free(pText);
        return pNode;
    }
    __forceinline const Node* FindNode(const LookupKey& tKey, const char* pText) const
    {
        Node** const ppFirst = ppBuckets;
        if (!ppFirst)
            return nullptr;
        const unsigned long long nHash = sub_0000000140064860(pText, tKey.nSize);
        // The function never reads its first argument; what the original passes there is not known, so a 0.
        return *(Node**)sub_0000000140069FB0(0, (Node_140CA9E50**)&ppFirst[(nBuckets - 1) & nHash], (const String_140CA9E50*)&tKey);
    }
};
struct Map_141333FF0
{
    unsigned long long nBucketCount;        // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void** sub_0000000141333FF0(Map_141333FF0* pMap, const String_140CA9E50* pKey);   // 0x0000000141333FF0
struct Set_1413340D0;
unsigned long long sub_00000001413340D0(Set_1413340D0* pThis, const String_140CA9E50& tKey);   // 0x00000001413340D0
// iblis: differs the key goes by address either way; the link knew that it isn't changed and passed the caller's own
bool sub_0000000141334190(void* pMap, void* pKey);   // 0x0000000141334190
struct Service
{
    char a00[0x58];
    Properties tProperties;                 // 0x58
};
struct Filter
{
    bool sub_0000000141394480(const Properties& tProperties);   // 0x0000000141394480
};
struct ISource
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void OnGone5(void* pEntry);
    virtual void OnGone6(void* pEntry);
    virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void OnLost(const Text_1413A0190& tName);
};
struct Owner
{
    char a00[0x38];
    ISource* pSource;                       // 0x38
    char a40[0x10];
    Filter* pFilter;                        // 0x50
    ISource tSource;                        // 0x58
    char a60[0x120 - 0x60];
    char aNames[0x40];                      // 0x120
    Map_141333FF0 tEntries;                 // 0x160

    void sub_0000000141387730(const Service& tService);   // 0x0000000141387730
};
// Told of the services that come and go.
struct Watcher
{
    void* pVtbl;                            // 0x00
    Owner* pOwner;                          // 0x08

    void Invoke(void* const& pUnused, const bool& bGone, const Service& tService);
};

// 0x0000000141388050
void Watcher::Invoke(void* const&, const bool& bGone, const Service& tService)
{
    Owner* const p = pOwner;
    if (bGone)
    {
        if (!p->pFilter->sub_0000000141394480(tService.tProperties))
        {
            const Properties::Node* const pName = tService.tProperties.Find("guid", 4);
            if (pName)
            {
                void* const pEntry = *sub_0000000141333FF0(&p->tEntries, (const String_140CA9E50*)&pName->tValue);
                sub_00000001413340D0((Set_1413340D0*)&p->tEntries, *(const String_140CA9E50*)&pName->tValue);
                if (pEntry)
                {
                    sub_0000000141334190(p->aNames, pEntry);
                    ((ISource*)&p->tSource)->OnGone5(pEntry);
                    p->pSource->OnLost(pName->tValue);
                }
            }
        }
    }
    else
        p->sub_0000000141387730(tService);
}
