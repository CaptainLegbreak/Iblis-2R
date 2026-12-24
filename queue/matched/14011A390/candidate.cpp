// Looks the object's name up in its map, ignoring case: the map's keys are upper case. Returns the entry's value, or
// the shared default when there is none.
#include <cctype>
typedef unsigned long long uint64_t;
uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs FreeType prototype; this unit spells the record types its own way
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A chained node: the next link, then its key.
struct Node_140C2E2D0
{
    Node_140C2E2D0* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
};
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct Text_14011A390
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is in the local buffer
    char aBuffer[16];                       // 0x18

    Text_14011A390(const char* szText, unsigned long long nLength) { sub_000000014005CDB0(this, szText, nLength); }
};

struct Node_14011A390
{
    Node_14011A390* pNext;                  // 0x00
    char aKey[0x28];                        // 0x08
    char aValue[8];                         // 0x30
};

struct Map_14011A390
{
    unsigned long long nBucketCount;        // 0x00
    Node_14011A390** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoadFactor;                   // 0x18
};

struct Object_14011A390
{
    Map_14011A390 tMap;                     // 0x00
    String_140C2E2D0 tName;                 // 0x20
};

struct Buffer;
extern Buffer g_00000001418F8210;   // 0x00000001418F8210

// 0x000000014011A390
Buffer* sub_000000014011A390(Object_14011A390* pObject)
{
    if (pObject->tMap.nCount == 0)
        return &g_00000001418F8210;
    Text_14011A390 tKey("", 0);
    ((String_1400357E0*)(&tKey))->assign(pObject->tName.pData, pObject->tName.nSize);
    char* pEnd = tKey.pData + tKey.nSize;
    for (char* p = tKey.pData; p != pEnd; ++p)
        *p = (char)toupper(*p);
    // non-original: the lookup and the key's destructor are written out with the text pointer read once, as retail's
    // whole-program optimisation (which sees that hashing and searching write no memory) leaves them
    unsigned long long nSize = tKey.nSize;
    char* pData = tKey.pData;
    Node_14011A390** ppBuckets = pObject->tMap.ppBuckets;
    Node_14011A390* pNode = (Node_14011A390*)ppBuckets;
    if (ppBuckets)
    {
        unsigned long long nIndex = sub_000000014005F960(pData, nSize);
        nIndex &= pObject->tMap.nBucketCount - 1;
        pNode = (Node_14011A390*)*sub_0000000140064A60(nIndex, (Node_140C2E2D0**)&ppBuckets[nIndex], (const String_140C2E2D0*)&tKey);
    }
    if (tKey.nCapacity >= 0)
        sub_0000000140B3AC60()->Free(pData);
    return pNode ? (Buffer*)pNode->aValue : &g_00000001418F8210;
}
