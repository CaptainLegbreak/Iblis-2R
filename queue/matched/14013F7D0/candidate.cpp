// Looks the object's name up in its map, ignoring case: the map's keys are upper case. Returns the entry's value, or
// the shared default when there is none.
#include <cctype>
typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs FreeType prototype; this unit spells the record types its own way
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A chained node: the next link, then its key.
struct Node_140CA9E50
{
    Node_140CA9E50* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
};
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct Text_14013F7D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is in the local buffer
    char aBuffer[16];                       // 0x18

    Text_14013F7D0(const char* szText, unsigned long long nLength) { sub_000000014005CDA0(this, szText, nLength); }
};

struct Node_14013F7D0
{
    Node_14013F7D0* pNext;                  // 0x00
    char aKey[0x28];                        // 0x08
    char aValue[8];                         // 0x30
};

struct Map_14013F7D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14013F7D0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoadFactor;                   // 0x18
};

struct Object_14013F7D0
{
    Map_14013F7D0 tMap;                     // 0x00
    String_140CA9E50 tName;                 // 0x20
};

struct Buffer;
extern Buffer g_00000001419E7270;   // 0x00000001419E7270

// 0x000000014013F7D0
Buffer* sub_000000014013F7D0(Object_14013F7D0* pObject)
{
    if (pObject->tMap.nCount == 0)
        return &g_00000001419E7270;
    Text_14013F7D0 tKey("", 0);
    ((String_140035890*)(&tKey))->assign(pObject->tName.pData, pObject->tName.nSize);
    char* pEnd = tKey.pData + tKey.nSize;
    for (char* p = tKey.pData; p != pEnd; ++p)
        *p = (char)toupper(*p);
    // non-original: the lookup and the key's destructor are written out with the text pointer read once, as retail's
    // whole-program optimisation (which sees that hashing and searching write no memory) leaves them
    unsigned long long nSize = tKey.nSize;
    char* pData = tKey.pData;
    Node_14013F7D0** ppBuckets = pObject->tMap.ppBuckets;
    Node_14013F7D0* pNode = (Node_14013F7D0*)ppBuckets;
    if (ppBuckets)
    {
        unsigned long long nIndex = sub_0000000140064860(pData, nSize);
        nIndex &= pObject->tMap.nBucketCount - 1;
        pNode = (Node_14013F7D0*)*sub_0000000140069FB0(nIndex, (Node_140CA9E50**)&ppBuckets[nIndex], (const String_140CA9E50*)&tKey);
    }
    if (tKey.nCapacity >= 0)
        sub_0000000140BB4BD0()->Free(pData);
    return pNode ? (Buffer*)pNode->aValue : &g_00000001419E7270;
}
