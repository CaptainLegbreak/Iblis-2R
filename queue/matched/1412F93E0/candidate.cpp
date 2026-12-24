// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
struct Node_140C2E2D0;
struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
// A name to look up. Its text stays where it is, which the link knew of the functions that look at it, so the pointer is read once.
struct LookupKey
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: inline storage
    char aBuffer[16];                       // 0x18

    __forceinline LookupKey(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline void Free(char* pOld)
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pOld);
    }
};
// The texts a service came with, by their names.
struct Properties
{
    struct Node
    {
        Node* pNext;                        // 0x00
        Text_141311330 tName;               // 0x08
        Text_141311330 tValue;              // 0x30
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
        const unsigned long long nHash = sub_000000014005F960(pText, tKey.nSize);
        // The function never reads its first argument; what the original passes there is not known, so a 0.
        return *(Node**)sub_0000000140064A60(0, (Node_140C2E2D0**)&ppFirst[(nBuckets - 1) & nHash], (const String_140C2E2D0*)&tKey);
    }
};
struct Map_1412AD520
{
    unsigned long long nBucketCount;        // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void** sub_00000001412AD520(Map_1412AD520* pMap, const String_140C2E2D0* pKey);   // 0x00000001412AD520
struct Set_1412AD600;
unsigned long long sub_00000001412AD600(Set_1412AD600* pThis, const String_140C2E2D0& tKey);   // 0x00000001412AD600
// iblis: differs the key goes by address either way; the link knew that it isn't changed and passed the caller's own
bool sub_00000001412AD6C0(void* pMap, void* pKey);   // 0x00000001412AD6C0
struct Service
{
    char a00[0x58];
    Properties tProperties;                 // 0x58
};
struct Filter
{
    bool sub_0000000141305600(const Properties& tProperties);   // 0x0000000141305600
};
struct ISource
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void OnGone5(void* pEntry);
    virtual void OnGone6(void* pEntry);
    virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void OnLost(const Text_141311330& tName);
};
struct Owner
{
    char a00[0x38];
    ISource* pSource;                       // 0x38
    char a40[0x10];
    Filter* pFilter;                        // 0x50
    ISource tSource;                        // 0x58
    char a60[0x128 - 0x60];
    char aNames[0x40];                      // 0x120
    Map_1412AD520 tEntries;                 // 0x160

    void sub_00000001412F8AC0(const Service& tService);   // 0x00000001412F8AC0
};
// Told of the services that come and go.
struct Watcher
{
    void* pVtbl;                            // 0x00
    Owner* pOwner;                          // 0x08

    void Invoke(void* const& pUnused, const bool& bGone, const Service& tService);
};

// 0x00000001412F93E0
void Watcher::Invoke(void* const&, const bool& bGone, const Service& tService)
{
    Owner* const p = pOwner;
    if (bGone)
    {
        if (!p->pFilter->sub_0000000141305600(tService.tProperties))
        {
            const Properties::Node* const pName = tService.tProperties.Find("guid", 4);
            if (pName)
            {
                void* const pEntry = *sub_00000001412AD520(&p->tEntries, (const String_140C2E2D0*)&pName->tValue);
                sub_00000001412AD600((Set_1412AD600*)&p->tEntries, *(const String_140C2E2D0*)&pName->tValue);
                if (pEntry)
                {
                    sub_00000001412AD6C0(p->aNames, pEntry);
                    ((ISource*)&p->tSource)->OnGone5(pEntry);
                    p->pSource->OnLost(pName->tValue);
                }
            }
        }
    }
    else
        p->sub_00000001412F8AC0(tService);
}
