// iblis: std:c++17
#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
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
    // the destructor: frees the text it was given, unless it is the string's own buffer
    __forceinline void Release(char* pText)
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140BB4BD0()->Free(pText);
    }
};

// A node of the engine's string-keyed hash map; this map's nodes hold an enum value after the key.
struct Node_140CA9E50;
struct EnumNode_140666760
{
    EnumNode_140666760* pNext;      // 0x00
    char aKey[0x28];                // 0x08
    int nValue;                     // 0x30
};

unsigned long long sub_0000000140064860(const void* pData, unsigned long long nSize);   // 0x0000000140064860
struct String_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

// The hash map from an enum's names to its values.
struct Map_140693DA0
{
    unsigned long long nBucketCount;    // 0x00
    Node_140CA9E50** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    // The node under tKey, or null.
    EnumNode_140666760* Find(const String_140035890& tKey)
    {
        Node_140CA9E50** ppFirst = ppBuckets;
        if (!ppFirst)
            return nullptr;
        unsigned long long nIndex = sub_0000000140064860(tKey.pData, tKey.nSize) & (nBucketCount - 1);
        return (EnumNode_140666760*)*sub_0000000140069FB0(nIndex, &ppFirst[nIndex], reinterpret_cast<const String_140CA9E50*>(&tKey));
    }
    EnumNode_140666760* End() { return nullptr; }
};
Map_140693DA0* sub_0000000140693DA0();   // 0x0000000140693DA0

struct StringView_1401EB9D0
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
// An enum's type object: finds a value by its name.
struct EnumType_1406681E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual int GetValue(const char* szName);
};
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
int sub_00000001400AB7F0(const char* szName);   // 0x00000001400AB7F0
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530

// Plays the sound with the given name: one of the ESOUND values, or else one from the sound table.
// 0x00000001406681E0
void sub_00000001406681E0(void* p)
{
    const StringView_1401EB9D0* pName = (const StringView_1401EB9D0*)p;
    int nSound = 0;
    EnumType_1406681E0* pType = (EnumType_1406681E0*)((long long)sub_0000000140665A70((const char*)("ESOUND")));
    const char* szName = pName->pData;
    Map_140693DA0* pMap = sub_0000000140693DA0();
    String_140035890 tKey(szName);
    char* pText = tKey.pData;
    EnumNode_140666760* pNode = pMap->Find(tKey);
    tKey.Release(pText);
    if (pNode != sub_0000000140693DA0()->End())
        nSound = pType->GetValue(pName->pData);
    else if (pName->nSize)
        nSound = sub_00000001400AB7F0((const char*)((void*)pName->pData));
    sub_000000014010F530(nSound, nullptr, nullptr, nullptr, false);
}
