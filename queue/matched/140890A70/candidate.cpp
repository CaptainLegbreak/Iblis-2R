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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

// A name with a 0x9A-character buffer of its own; the capacity's top bit marks storage it does not own.
struct Name_140890A70
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18

    Name_140890A70(const char* pText)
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
            ((String_1400357E0*)this)->reserve(nLength);
            if (nLength)
                memcpy(pData, pText, nLength);
        }
        else
        {
            nLength = 0;
            nCapacity = 0x800000000000009AULL;
            ((String_1400357E0*)this)->reserve(0);
        }
        pData[nLength] = 0;
        nSize = nLength;
    }
    // non-original: a destructor that is given the pointer the lookup read; link-time code generation knew the lookup leaves the key alone
    void Destroy(char* pText)
    {
        if (!(nCapacity & 0x8000000000000000ULL))
            sub_0000000140B3AC60()->Free(pText);
    }
};

struct Resource_14089C0D0
{
    char aUnk00[0xC4];                      // 0x00
    std::atomic<int> nUses;                 // 0xC4

    void Release();   // 0x000000014089C0D0
};
struct Ref_140890A70
{
    Resource_14089C0D0* p;                  // 0x00

    Ref_140890A70() : p(nullptr) {}
    Ref_140890A70(const Ref_140890A70& tOther) : p(tOther.p)
    {
        if (p)
            p->nUses.fetch_add(1);
    }
};

unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Node_140C2E2D0;
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct Node_140890A70
{
    Node_140890A70* pNext;                  // 0x00
    char aName[0xB8];                       // 0x08
    Ref_140890A70 tValue;                   // 0xC0
};
struct Map_140890A70
{
    unsigned long long nBuckets;            // 0x00
    Node_140890A70** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Node_140890A70* Find(const Name_140890A70& tKey, const char* pText) const
    {
        Node_140890A70** ppData = ppBuckets;
        if (!ppData)
            return nullptr;
        const unsigned long long nHash = sub_000000014005F960(pText, tKey.nSize);
        const unsigned long long nIndex = nHash & (nBuckets - 1);
        return *(Node_140890A70**)sub_0000000140064A60(nIndex, (Node_140C2E2D0**)&ppData[nIndex], (const String_140C2E2D0*)&tKey);
    }
};
struct Registry_140890A70
{
    void* pLock;                            // 0x00
    Map_140890A70 tMap;                     // 0x08

    Ref_140890A70 Find(const char* pName);
};

// Looks a resource up by its name and returns a reference to it, or none.
// 0x0000000140890A70
Ref_140890A70 Registry_140890A70::Find(const char* pName)
{
    Ref_140890A70 tResult;
    AcquireSRWLockExclusive(&pLock);
    Node_140890A70* pNode;
    {
        Name_140890A70 tKey(pName);
        const Name_140890A70& tName = tKey;
        char* const pText = tName.pData;
        pNode = tMap.Find(tName, pText);
        tKey.Destroy(pText);
    }
    if (pNode)
    {
        Ref_140890A70 tValue(pNode->tValue);
        if (tResult.p)
            tResult.p->Release();
        tResult.p = tValue.p;
    }
    ReleaseSRWLockExclusive(&pLock);
    return tResult;
}
