#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1406092D0;
void sub_0000000140069D50(String_1406092D0* pString, const char* pText);   // 0x0000000140069D50
// iblis: differs it is the string's constructor from a C string: this caller passes the text in rdx

// A string held by value: a negative capacity means the storage is not owned.
struct String_1406092D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_1406092D0(const char* pText) { sub_0000000140069D50(this, pText); }
    ~String_1406092D0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Target_1406092D0
{
    virtual void Destroy(int bFree);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern const char g_000000014173BA48[];   // 0x000000014173BA48

// A callable kept inline behind its vtable, capturing the table's path.
struct Callback_1406092D0
{
    unsigned long long aWords[5];

    Callback_1406092D0(const char* pPath)
    {
        aWords[0] = (unsigned long long)g_000000014173BA48;
        aWords[1] = (unsigned long long)pPath;
    }
    ~Callback_1406092D0()
    {
        Target_1406092D0* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_1406092D0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1406092D0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

// A request to load one data table: its path, a priority and what to call once loaded.
struct TableRequest_1406092D0
{
    String_1406092D0 sPath;                 // 0x00
    char _unk0x28[0xB8 - 0x28];
    unsigned char nPriority;                // 0xB8
    Callback_1406092D0 tOnLoaded;           // 0xC0

    TableRequest_1406092D0(const char* pPath) : sPath(pPath), nPriority(100), tOnLoaded(pPath) {}
};

// A shared control block.
struct Counts_1406092D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // +0x10
    virtual void DeleteThis();              // +0x18
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    void Release()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            if (_InterlockedDecrement(&nWeaks) == 0)
                DeleteThis();
        }
    }
};

// A shared reference to a loaded table.
struct Handle_1406092D0
{
    void* pObject;
    Counts_1406092D0* pCounts;

    Handle_1406092D0(const Handle_1406092D0& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts)
    {
        Counts_1406092D0* pC = pCounts;
        if (pC)
        {
            long n = pC->nUses;
            if (n)
            {
                do
                {
                    long nOld = _InterlockedCompareExchange(&pC->nUses, n + 1, n);
                    if (nOld == n)
                        return;
                    n = nOld;
                } while (n);
            }
            pObject = 0;
        }
    }
    ~Handle_1406092D0()
    {
        if (pCounts)
        {
            if (_InterlockedDecrement(&pCounts->nUses) == 0)
            {
                pCounts->Destroy();
                if (_InterlockedDecrement(&pCounts->nWeaks) == 0)
                    pCounts->DeleteThis();
            }
        }
    }
};

struct TableLoader_1407B9990
{
    Handle_1406092D0 sub_00000001407B9E10(TableRequest_1406092D0& tRequest, bool bNow);   // 0x00000001407B9E10
};
TableLoader_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990

// Loads data/hd/global/excel/AttackFXGlobals.json now.
// 0x00000001406092D0
void sub_00000001406092D0()
{
    const char* pPath = "data/hd/global/excel/AttackFXGlobals.json";
    TableRequest_1406092D0 tRequest(pPath);
    Handle_1406092D0 tTable = sub_00000001407B9990()->sub_00000001407B9E10(tRequest, true);
    {
        Handle_1406092D0 tCopy(tTable);
    }
}
