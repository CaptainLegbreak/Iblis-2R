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

// A node of the engine's string-keyed hash map; this map's nodes hold a pointer after the key.
struct Node_140CA9E50;
struct PtrNode_141388630
{
    PtrNode_141388630* pNext;      // 0x00
    char aKey[0x28];                // 0x08
    void* pValue;                   // 0x30
};

unsigned long long sub_0000000140064860(const char* pData, unsigned long long nSize);   // 0x0000000140064860
struct String_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

// A hash map from names to objects.
struct NameMap_141388630
{
    unsigned long long nBucketCount;    // 0x00
    Node_140CA9E50** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    // The node under tKey, or null.
    PtrNode_141388630* Find(const String_140035890& tKey)
    {
        Node_140CA9E50** ppNode = ppBuckets;
        if (ppNode)
        {
            unsigned long long nIndex = sub_0000000140064860(tKey.pData, tKey.nSize) & (nBucketCount - 1);
            ppNode = (Node_140CA9E50**)*sub_0000000140069FB0(nIndex, &ppNode[nIndex], reinterpret_cast<const String_140CA9E50*>(&tKey));
        }
        return (PtrNode_141388630*)ppNode;
    }
    PtrNode_141388630* End() { return nullptr; }
};
struct ILock_141388630
{
    virtual void Slot0();
    virtual void Lock(int nFlags);      // 0x08
    virtual void Unlock();              // 0x10
};

struct Registry_141388630
{
    char pad0x00[0xB0];
    NameMap_141388630 tByName;          // 0xB0
};

struct Owner_141388630
{
    char pad0x00[0x08];
    ILock_141388630* pLock;             // 0x08
    Registry_141388630* pRegistry;      // 0x10

    void* sub_0000000141388630(const char* szName);
};

// The object registered under szName, or null; looked up under the lock.
// 0x0000000141388630
void* Owner_141388630::sub_0000000141388630(const char* szName)
{
    ILock_141388630* pLock = this->pLock;
    pLock->Lock(0);
    NameMap_141388630* pMap = &pRegistry->tByName;
    String_140035890 tKey(szName);
    char* pText = tKey.pData;
    PtrNode_141388630* pNode = pMap->Find(tKey);
    tKey.Release(pText);
    void* pResult = pNode ? pNode->pValue : nullptr;
    pLock->Unlock();
    return pResult;
}
