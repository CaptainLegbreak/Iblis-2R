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
    // the destructor: frees the text it was given, unless it is the string's own buffer
    __forceinline void Release(char* pText)
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pText);
    }
};

// A node of the engine's string-keyed hash map; this map's nodes hold an enum value after the key.
struct Node_140C2E2D0;
struct EnumNode_1405F6E20
{
    EnumNode_1405F6E20* pNext;      // 0x00
    char aKey[0x28];                // 0x08
    int nValue;                     // 0x30
};

uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

// The hash map from an enum's names to its values.
struct Map_140626A40
{
    unsigned long long nBucketCount;    // 0x00
    Node_140C2E2D0** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    // The node under tKey, or null.
    EnumNode_1405F6E20* Find(const String_1400357E0& tKey)
    {
        Node_140C2E2D0** ppNode = ppBuckets;
        if (ppNode)
        {
            unsigned long long nIndex = sub_000000014005F960((const void*)tKey.pData, tKey.nSize) & (nBucketCount - 1);
            ppNode = (Node_140C2E2D0**)*sub_0000000140064A60(nIndex, &ppNode[nIndex], reinterpret_cast<const String_140C2E2D0*>(&tKey));
        }
        return (EnumNode_1405F6E20*)ppNode;
    }
    EnumNode_1405F6E20* End() { return nullptr; }
};
Map_140626A40* sub_0000000140626A40();   // 0x0000000140626A40

struct EnumType_1405F6E20
{
    int sub_0000000140636D40(const char* szName);
};

// The enum value named szName, or 0 when there is none.
// 0x0000000140636D40
int EnumType_1405F6E20::sub_0000000140636D40(const char* szName)
{
    Map_140626A40* pMap = sub_0000000140626A40();
    String_1400357E0 tKey(szName);
    char* pText = tKey.pData;
    EnumNode_1405F6E20* pNode = pMap->Find(tKey);
    tKey.Release(pText);
    return pNode != sub_0000000140626A40()->End() ? pNode->nValue : 0;
}
