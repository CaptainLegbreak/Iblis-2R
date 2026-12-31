// iblis: std:c++17
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Virtual0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Free(void* pMemory);                                          // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_1400357E0(const char* szText)
    {
        sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};
struct String_000000014005D040
{
    char aData[0x28];

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

struct TypeInfo_1405F5C60;
struct Node_140C2E2D0;
struct String_140C2E2D0;

struct TypePair_1405F5C60
{
    String_000000014005D040 tKey;       // 0x00
    TypeInfo_1405F5C60* pValue;         // 0x28

    TypePair_1405F5C60(String_000000014005D040&& t) : tKey(static_cast<String_000000014005D040&&>(t)), pValue(nullptr) {}
};
// A node of the engine's string-keyed hash map; this map's nodes hold the described type.
struct TypeNode_1405F5C60
{
    TypeNode_1405F5C60* pNext;          // 0x00
    TypePair_1405F5C60 tPair;           // 0x08
};

unsigned long long sub_000000014005F960(const void* pData, unsigned long long nSize);   // 0x000000014005F960
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct BlzHashTable;
void sub_1405F6F00(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x00000001405F6F00

// The hash map from a type's name to its description.
struct TypeMap_1405F5C60
{
    unsigned long long nBucketCount;    // 0x00
    TypeNode_1405F5C60** ppBuckets;     // 0x08
    unsigned long long nCount;          // 0x10
    float fMaxLoadFactor;               // 0x18

    __forceinline TypeInfo_1405F5C60*& operator[](String_1400357E0&& tKey)
    {
        if (!ppBuckets)
            // The rebuild never reads its first argument, and the original doesn't set it: its value there isn't known.
            sub_1405F6F00(nullptr, nBucketCount);
        TypeNode_1405F5C60** ppFirst = ppBuckets;
        unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
        nHash &= nBucketCount - 1;
        TypeNode_1405F5C60** ppBucket = &ppFirst[nHash];
        TypeNode_1405F5C60* pNode = *(TypeNode_1405F5C60**)sub_0000000140064A60(nHash, (Node_140C2E2D0**)ppBucket, (const String_140C2E2D0*)&tKey);
        if (!pNode)
        {
            pNode = (TypeNode_1405F5C60*)sub_0000000140B3AC60()->Alloc(sizeof(TypeNode_1405F5C60), 16);
            pNode->pNext = *ppBucket;
            new (&pNode->tPair) TypePair_1405F5C60(reinterpret_cast<String_000000014005D040&&>(tKey));
            *ppBucket = pNode;
            ++nCount;
            if ((float)nCount / (float)nBucketCount > fMaxLoadFactor)
                sub_1405F6F00(nullptr, nBucketCount * 2);
        }
        return pNode->tPair.pValue;
    }
};
extern TypeMap_1405F5C60 g_00000001419995B8;   // 0x00000001419995B8
// iblis: differs the units that only look a name up declare the map's first member alone; this one uses the whole map

struct Field_1405F5C60
{
    const char* szName;                 // 0x00
    char unk08[0x28];
};

struct TypeInfo_1405F5C60
{
    virtual void Virtual0();   // 0x00000001405F5E50
    virtual void* void_vtable();   // 0x0000000140078600
    // iblis: differs three different slots share this one "return null" body; the parameters only tell their declarations apart
    virtual void* void_vtable(int);   // 0x0000000140078600
    // iblis: differs three different slots share this one "return null" body; the parameters only tell their declarations apart
    virtual void* void_vtable(long);   // 0x0000000140078600
    // iblis: differs three different slots share this one "return null" body; the parameters only tell their declarations apart
    virtual void Virtual4();   // 0x0000000140063C80
    virtual void Virtual5();   // 0x00000001405F6280

    const char* szName;                 // 0x08
    void* p10;                          // 0x10
    const Field_1405F5C60* pFields;     // 0x18
    int nFields;                        // 0x20

    TypeInfo_1405F5C60(const char* szTypeName, void* p, const Field_1405F5C60* pFieldList);
};

// Describes a type by its name and its fields (the list ends at a field without a name) and registers it by name.
// 0x00000001405F5C60
TypeInfo_1405F5C60::TypeInfo_1405F5C60(const char* szTypeName, void* p, const Field_1405F5C60* pFieldList)
    : szName(szTypeName), p10(p), pFields(pFieldList), nFields(0)
{
    while (pFieldList && pFieldList[nFields].szName)
        ++nFields;
    g_00000001419995B8[szTypeName] = this;
}
