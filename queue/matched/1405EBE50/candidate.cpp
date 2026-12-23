// iblis: std:c++17
#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" void _ReadWriteBarrier();
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8, _ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string held by value: a negative capacity means the storage is not owned.
struct String_140069D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    ~String_140069D50()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Target_1405EBE50
{
    virtual void Destroy(int bFree);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern void* g_000000014173AFA0[];   // 0x000000014173AFA0

// A callable kept inline behind its vtable, capturing the table's path.
struct Callback_1405EBE50
{
    unsigned long long aWords[10];

    Callback_1405EBE50()
    {
        aWords[0] = (unsigned long long)g_000000014173AFA0;
    }
    ~Callback_1405EBE50()
    {
        Target_1405EBE50* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1405EBE50*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1405EBE50*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

// A request to load one data table: its path, a priority and what to call once loaded.
struct TableRequest_1405EBE50
{
    String_140069D50 sPath;                 // 0x00
    char _unk0x28[0xB8 - 0x28];
    unsigned char nPriority;                // 0xB8
    Callback_1405EBE50 tOnLoaded;           // 0xC0

    TableRequest_1405EBE50(const char* pPath) : sPath(pPath), nPriority(100) {}
};

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        _ReadWriteBarrier();                // an atomic load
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

struct Handle_1405EBE50
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_1405EBE50(const Handle_1405EBE50& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_1405EBE50()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Handle_1405EBE50 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const TableRequest_1405EBE50& tRequest, int nMode);   // 0x00000001407B9E10
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990

// A table that notes whether it is loaded.
struct Table_1405EBE50
{
    char _unk0x00[0x130];
    volatile char bLoaded;                  // 0x130
};

// Clears the loaded flag and loads the table's file now.
// 0x00000001405EBE50
void sub_00000001405EBE50(Table_1405EBE50* pTable)
{
    TableRequest_1405EBE50 tRequest("data/hd/global/excel/gameplay_translation_settings.json");
    _InterlockedExchange8(&pTable->bLoaded, 0);
    const Loaded_1407B9E10 tLoaded = static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990()))->Load(tRequest, 1);
    Handle_1405EBE50 tHandle(tLoaded.tResource);
}
