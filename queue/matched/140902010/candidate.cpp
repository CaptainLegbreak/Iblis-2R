#include <atomic>
#include <string.h>

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nLength);   // 0x000000014005CEC0

// A name with a 0x9A-character buffer of its own; the capacity's top bit marks storage it does not own.
struct Name_140902010
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18

    Name_140902010(const char* pText)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
        unsigned long long nLength;
        if (*pText)
        {
            nLength = strlen(pText);
            nCapacity = 0x800000000000009AULL;
            sub_000000014005CEC0((String_140035890*)this, nLength);
            if (nLength)
                memcpy(pData, pText, nLength);
        }
        else
        {
            nLength = 0;
            nCapacity = 0x800000000000009AULL;
            sub_000000014005CEC0((String_140035890*)this, 0);
        }
        pData[nLength] = 0;
        nSize = nLength;
    }
    // non-original: a destructor that is given the pointer the lookup read; link-time code generation knew the lookup leaves the key alone
    void Destroy(char* pText)
    {
        if (!(nCapacity & 0x8000000000000000ULL))
            sub_0000000140BB4BD0()->Free(pText);
    }
};

struct Resource_14090D6F0
{
    char aUnk00[0xC4];                      // 0x00
    std::atomic<int> nUses;                 // 0xC4

    void Release();   // 0x000000014090D6F0
};
struct Ref_140902010
{
    Resource_14090D6F0* p;                  // 0x00

    Ref_140902010() : p(nullptr) {}
    Ref_140902010(const Ref_140902010& tOther) : p(tOther.p)
    {
        if (p)
            p->nUses.fetch_add(1);
    }
};

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50;
struct String_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct Node_140902010
{
    Node_140902010* pNext;                  // 0x00
    char aName[0xB8];                       // 0x08
    Ref_140902010 tValue;                   // 0xC0
};
struct Map_140902010
{
    unsigned long long nBuckets;            // 0x00
    Node_140902010** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Node_140902010* Find(const Name_140902010& tKey, const char* pText) const
    {
        Node_140902010** ppData = ppBuckets;
        if (!ppData)
            return nullptr;
        const unsigned long long nHash = sub_0000000140064860(pText, tKey.nSize);
        const unsigned long long nIndex = nHash & (nBuckets - 1);
        return *(Node_140902010**)sub_0000000140069FB0(nIndex, (Node_140CA9E50**)&ppData[nIndex], (const String_140CA9E50*)&tKey);
    }
};
struct Registry_140902010
{
    void* pLock;                            // 0x00
    Map_140902010 tMap;                     // 0x08

    Ref_140902010 Find(const char* pName);
};

// Looks a resource up by its name and returns a reference to it, or none.
// 0x0000000140902010
Ref_140902010 Registry_140902010::Find(const char* pName)
{
    Ref_140902010 tResult;
    AcquireSRWLockExclusive(&pLock);
    Node_140902010* pNode;
    {
        Name_140902010 tKey(pName);
        const Name_140902010& tName = tKey;
        char* const pText = tName.pData;
        pNode = tMap.Find(tName, pText);
        tKey.Destroy(pText);
    }
    if (pNode)
    {
        Ref_140902010 tValue(pNode->tValue);
        if (tResult.p)
            tResult.p->Release();
        tResult.p = tValue.p;
    }
    ReleaseSRWLockExclusive(&pLock);
    return tResult;
}
