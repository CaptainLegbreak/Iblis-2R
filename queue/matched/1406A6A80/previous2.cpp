// iblis: std:c++17
#include <cstdint>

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

uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860
struct String_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

// The hash map from an enum's names to its values.
struct NameMap_140666760
{
    unsigned long long nBucketCount;    // 0x00
    Node_140CA9E50** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    // The node under tKey, or null.
    EnumNode_140666760* Find(const String_140035890& tKey)
    {
        Node_140CA9E50** ppNode = ppBuckets;
        if (ppNode)
        {
            unsigned long long nIndex = sub_0000000140064860((const void*)tKey.pData, tKey.nSize) & (nBucketCount - 1);
            ppNode = (Node_140CA9E50**)*sub_0000000140069FB0(nIndex, &ppNode[nIndex], reinterpret_cast<const String_140CA9E50*>(&tKey));
        }
        return (EnumNode_140666760*)ppNode;
    }
    EnumNode_140666760* End() { return nullptr; }
};
NameMap_140666760* sub_0000000140695EC0();   // 0x0000000140695EC0

struct EnumType_140666760
{
    int sub_00000001406A6A80(const char* szName);
};

// The enum value named szName, or 0 when there is none.
// 0x00000001406A6A80
int EnumType_140666760::sub_00000001406A6A80(const char* szName)
{
    NameMap_140666760* pMap = sub_0000000140695EC0();
    String_140035890 tKey(szName);
    char* pText = tKey.pData;
    EnumNode_140666760* pNode = pMap->Find(tKey);
    tKey.Release(pText);
    return pNode != sub_0000000140695EC0()->End() ? pNode->nValue : 0;
}
