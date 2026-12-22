// iblis: std:c++17
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_140035890(const char* szText)
    {
        sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
    }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
};
struct String_000000014005D060
{
    char aData[0x28];

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

struct TypeInfo_1406655A0;
struct Node_140CA9E50;
struct String_140CA9E50;

// A node of the engine's string-keyed hash map; this map's nodes hold the described type.
struct TypeNode_1406655A0
{
    TypeNode_1406655A0* pNext;          // 0x00
    String_000000014005D060 tKey;       // 0x08
    TypeInfo_1406655A0* pValue;         // 0x30
};

unsigned long long sub_0000000140064860(const void* pData, unsigned long long nSize);   // 0x0000000140064860
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct BlzHashTable;
void sub_140666840(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140666840

// The hash map from a type's name to its description.
struct TypeMap_1406655A0
{
    unsigned long long nBucketCount;    // 0x00
    TypeNode_1406655A0** ppBuckets;     // 0x08
    unsigned long long nCount;          // 0x10
    float fMaxLoadFactor;               // 0x18

    static __forceinline void Rehash1(unsigned long long nRequested)
    {
        union { unsigned long long n; BlzHashTable* p; } u;
        sub_140666840(u.p, nRequested);
    }

    TypeInfo_1406655A0*& operator[](String_140035890&& tKey)
    {
        if (!ppBuckets)
            sub_140666840((BlzHashTable*)nBucketCount, nBucketCount);
        TypeNode_1406655A0** ppTable = ppBuckets;
        unsigned long long nIndex = sub_0000000140064860(tKey.pData, tKey.nSize) & (nBucketCount - 1);
        TypeNode_1406655A0** ppBucket = &ppTable[nIndex];
        TypeNode_1406655A0* pNode = (TypeNode_1406655A0*)*sub_0000000140069FB0(nIndex, (Node_140CA9E50**)ppBucket, (const String_140CA9E50*)&tKey);
        if (!pNode)
        {
            pNode = (TypeNode_1406655A0*)sub_0000000140BB4BD0()->Alloc(sizeof(TypeNode_1406655A0), 16);
            pNode->pNext = *ppBucket;
            new (&pNode->tKey) String_000000014005D060(reinterpret_cast<String_000000014005D060&&>(tKey));
            pNode->pValue = nullptr;
            *ppBucket = pNode;
            ++nCount;
            if ((float)nCount / (float)nBucketCount > fMaxLoadFactor)
                sub_140666840((BlzHashTable*)nBucketCount, nBucketCount * 2);
        }
        return pNode->pValue;
    }
};
extern TypeMap_1406655A0 g_0000000141A88790;   // 0x0000000141A88790

struct Field_1406655A0
{
    const char* szName;                 // 0x00
    char unk08[0x28];
};

int sub_0000000140087430();   // 0x0000000140087430

struct TypeInfo_1406655A0
{
    virtual void Slot0();   // 0x0000000140665790
    virtual int Slot1();    // 0x0000000140087430
    virtual int Slot2();    // 0x0000000140087430
    virtual int Slot3();    // 0x0000000140087430
    virtual void Slot4();   // 0x000000014005F410
    virtual void Slot5();   // 0x0000000140665BC0

    const char* szName;                 // 0x08
    void* p10;                          // 0x10
    const Field_1406655A0* pFields;     // 0x18
    int nFields;                        // 0x20

    TypeInfo_1406655A0(const char* szTypeName, void* p, const Field_1406655A0* pFieldList);
};

// Describes a type by its name and its fields (the list ends at a field without a name) and registers it by name.
// 0x00000001406655A0
TypeInfo_1406655A0::TypeInfo_1406655A0(const char* szTypeName, void* p, const Field_1406655A0* pFieldList)
    : szName(szTypeName), p10(p), pFields(pFieldList), nFields(0)
{
    while (pFieldList && pFieldList[nFields].szName)
        ++nFields;
    TypeInfo_1406655A0*& rValue = g_0000000141A88790[szTypeName];
    rValue = this;
}
