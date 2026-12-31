// iblis: std:c++17
// load a file and build an object from it
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8, _InterlockedExchange)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    void reserve(unsigned long long nLength);   // 0x000000014005CEA0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    char aBuffer[0xA0];                     // 0x18

    String_140064800(const char* pText);    // 0x0000000140064800
    ~String_140064800()
    {
        if (!bInline)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_14086FF90
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_14086FF90
{
    unsigned long long aWords[10];

    Function_14086FF90() { aWords[0] = 1; }
    ~Function_14086FF90()
    {
        Handler_14086FF90* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_14086FF90*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_14086FF90*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;                    // 0x08
    long nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A shared reference to a resource; a copy is taken only while the resource is still alive.
struct Handle_14086FF90
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_14086FF90(Handle_14086FF90&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    Handle_14086FF90(const Handle_14086FF90& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_14086FF90()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001407D5F40* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Request_14086FF90;

// What a load returns: the resource and a flag.
struct Loaded_14074A160
{
    Handle_14086FF90 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_140749CE0
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_14074A160 Load(const Request_14086FF90& tRequest, int nMode);   // 0x000000014074A160
    __forceinline Handle_14086FF90 LoadNow(const Request_14086FF90& tRequest, int nMode = 0)
    {
        const Loaded_14074A160 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
__forceinline Loader_140749CE0* GetLoader() { return static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0())); }



// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_14086FF90
{
    String_140064800 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14086FF90 tOnLoaded;           // 0xC0

    Request_14086FF90(const char* szPath) : sPath(szPath), nPriority(100) {}
};

struct Handles
{
    Handle_14086FF90* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
};
struct Array;
struct SharedVector_14025BD10;
void sub_000000014025C070(Array* pArray, unsigned long long nRequired);   // 0x000000014025C070
void sub_000000014025BD10(SharedVector_14025BD10* pArray);   // 0x000000014025BD10
struct LoadedTables : Handles
{
    char aLocal[19 * sizeof(Handle_14086FF90)];   // 0x18

    LoadedTables()
    {
        pData = (Handle_14086FF90*)aLocal;
        nCount = 0;
        nCapacity = 19;
        bInline = 1;
    }
    ~LoadedTables() { sub_000000014025BD10((SharedVector_14025BD10*)this); }
    __forceinline void PushBack(Handle_14086FF90&& tValue)
    {
        const unsigned long long nIndex = &tValue - pData;
        if (nCount == nCapacity)
            sub_000000014025C070((Array*)this, nCapacity + 1);
        Handle_14086FF90* pTo = pData + nCount;
        if (nIndex < nCount)
            new (pTo) Handle_14086FF90((Handle_14086FF90&&)pData[nIndex]);
        else
            new (pTo) Handle_14086FF90((Handle_14086FF90&&)tValue);
        ++nCount;
    }
};

struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
struct Node_0000000140077380
{
    Node_0000000140077380* pNext;           // 0x00
    StringView_0000000140077380 tKey;       // 0x08
    unsigned short nId;                     // 0x18
    const char* szText;                     // 0x20
    unsigned long long nLength;             // 0x28
};
Node_0000000140077380* sub_0000000140077380(void* pTable, Node_0000000140077380* pBefore, const StringView_0000000140077380* pKey);   // 0x0000000140077380
struct sub_0000000140477D10_Table
{
    unsigned long long nBucketCount;        // 0x00
    Node_0000000140077380** ppBuckets;      // 0x08
    char aUnk10[0x10];                      // 0x10

    Node_0000000140077380* FindNode(const StringView_0000000140077380& tKey)
    {
        Node_0000000140077380** const pp = ppBuckets;
        if (pp)
        {
            unsigned long long nBucket = sub_000000014005F960(tKey.pData, tKey.nSize);
            nBucket &= nBucketCount - 1;
            // The callee never reads its first argument.
            return sub_0000000140077380(nullptr, reinterpret_cast<Node_0000000140077380*>(&pp[nBucket]), &tKey)->pNext;
        }
        return nullptr;
    }
};
extern sub_0000000140477D10_Table g_000000014190A3C0;   // 0x000000014190A3C0
extern sub_0000000140477D10_Table g_000000014190A3E0;   // 0x000000014190A3E0
extern String_1400357E0 g_0000000141901A38;   // 0x0000000141901A38
// iblis: differs the string whose storage starts here; other units only pass its address on
extern String_1400357E0 g_0000000141903018;   // 0x0000000141903018
// iblis: differs the string whose storage starts here; other units only pass its address on
extern String_1400357E0 g_00000001419018F8;   // 0x00000001419018F8
// iblis: differs the default text is a string of its own; other units read only its text pointer
extern unsigned short g_000000014189F6E4;   // 0x000000014189F6E4
extern const char* const g_0000000141574880[17];   // 0x0000000141574880
extern const char* const g_00000001415747E0[19];   // 0x00000001415747E0

bool sub_0000000140476C60(const char* szFile, bool bLegacy);   // 0x0000000140476C60

// Loads the string tables: with the flag also the tables that only go with it. All files are asked for first, so that they load side by side,
// then each is read. The text for a missing string comes from the tables too. True when every table was read.
// 0x00000001404776E0
bool sub_00000001404776E0(bool bLegacy)
{
    sub_0000000140477D10_Table* const pTable = bLegacy ? &g_000000014190A3C0 : &g_000000014190A3E0;
    g_0000000141901A38.reserve(0x13D620);
    g_0000000141903018.reserve(0x704E0);
    bool bOk = true;
    if (bLegacy)
    {
        for (unsigned int i = 0; i < 17; ++i)
            if (!sub_0000000140476C60(g_0000000141574880[i], bLegacy))
                bOk = false;
    }
    {
        LoadedTables tLoaded;
        for (unsigned int i = 0; i < 19; ++i)
        {
            Loader_140749CE0* pLoader = GetLoader();
            Request_14086FF90 tRequest(g_00000001415747E0[i]);
            tLoaded.PushBack(pLoader->LoadNow(tRequest, 1));
        }
        for (unsigned int i = 0; i < 19; ++i)
            if (!sub_0000000140476C60(g_00000001415747E0[i], bLegacy))
                bOk = false;
        if (Node_0000000140077380* pNode = pTable->FindNode(StringView_0000000140077380{ "strMissingString", 16 }))
        {
            g_00000001419018F8.assign(pNode->szText, pNode->nLength);
            g_000000014189F6E4 = pNode->nId;
        }
    }
    return bOk;
}
