#include <ciso646>
#include <intrin.h>
#include <new>
#include <atomic>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }

inline void* Alloc_140775600(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
inline void Free_140775600(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
// The characters of a shared text, after their count and length.
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[16];                         // 0x20: the characters, or the address of them

    __forceinline char* Data()
    {
        char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(char**)sz;
    }
    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            Free_140775600(this);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct NoInit_140775600 {};
struct Ref_140775600 : SharedRef_00000001405A5060
{
    __forceinline Ref_140775600() { pShared = nullptr; }
    __forceinline Ref_140775600(Shared_00000001405A5060* p) { pShared = p; if (p) p->AddRef(); }
    __forceinline Ref_140775600(const Ref_140775600& t) { pShared = t.pShared; if (pShared) pShared->AddRef(); }
    __forceinline Ref_140775600(NoInit_140775600) {}
    __forceinline static Ref_140775600 Make(const char* pText, unsigned int nLength);
    // Assigns by value: the parameter carries the old text away.
    __forceinline void Take(Ref_140775600 t)
    {
        Shared_00000001405A5060* const pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        sub_00000001405AD780(&t, nullptr);
        t.Leave();
        t.pShared = nullptr;
    }
    __forceinline void Leave()
    {
        if (pShared && (*(std::atomic<int>*)&pShared->nRefs)-- == 1)
        {
            Shared_00000001405A5060* const p = pShared;
            p->Destroy(0);
            Free_140775600(p);
        }
    }
    __forceinline void Drop() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); pShared = nullptr; }
    __forceinline ~Ref_140775600() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); }
};

extern "C" __declspec(dllimport) void AcquireSRWLockShared(void** ppLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(void** ppLock);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void** ppLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void** ppLock);
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Key_140776040
{
    const void* pData;              // 0x00
    unsigned int nLength;           // 0x08
};
struct Table_140776040;
int* sub_0000000140776040(Table_140776040* pTable, Key_140776040* pKey);   // 0x0000000140776040
struct Array_140775B00
{
    bool Reserve(unsigned int nEntries);   // 0x0000000140775B00
};
struct Table_1407758F0
{
    bool sub_00000001407758F0(unsigned int nCount);   // 0x00000001407758F0
};
__declspec(noalias) Ref_140775600* sub_0000000140773860(Ref_140775600* pOut, const char* pText, unsigned int nLength);   // 0x0000000140773860

__forceinline Ref_140775600 Ref_140775600::Make(const char* pText, unsigned int nLength)
{
    if (nLength == 0)
        return Ref_140775600();
    NoInit_140775600 tNo;
    Ref_140775600 tNew(tNo);
    return Ref_140775600(*sub_0000000140773860(&tNew, pText, nLength));

}
struct Entry_140775600
{
    Ref_140775600 tText;                    // 0x00
    unsigned int nHash;             // 0x08
};
struct Names_140775600
{
    void* pLock;                    // 0x00
    int* pSlots;                    // 0x08
    unsigned int nCapacity;         // 0x10
    unsigned int nUsed;             // 0x14
    Entry_140775600** ppPages;              // 0x18
    void* pOld;                     // 0x20
    unsigned int nPages;            // 0x28
    unsigned int nPageRoom;         // 0x2C
    std::atomic<int> nNext;         // 0x30

    __forceinline int Find(Key_140776040& tKey) { return *sub_0000000140776040(reinterpret_cast<Table_140776040*>(&pSlots), &tKey); }
    __forceinline Entry_140775600& At(unsigned long long n) { return ppPages[n >> 7][n & 127]; }
    __forceinline unsigned int Insert(const int& nValue);
};
extern Names_140775600* g_0000000141CF8E20;   // 0x0000000141CF8E20

__forceinline unsigned int Names_140775600::Insert(const int& nValue)
{
    if (nValue < 0)
        return g_0000000141C48F60;
    if (nUsed * 2 + 1 > nCapacity)
    {
        const unsigned int nMore = nCapacity * 2;
        unsigned int nWant = 32;
        if (nMore >= nWant)
            nWant = nMore;
        if (!reinterpret_cast<Table_1407758F0*>(&pSlots)->sub_00000001407758F0(nWant))
            return g_0000000141C48F60;
    }
    const unsigned int nMask = nCapacity - 1;
    unsigned int nSlot = g_0000000141CF8E20->At(static_cast<unsigned int>(nValue)).nHash & nMask;
    unsigned int nProbe = 0;
    int nOther = pSlots[nSlot];
    while (nOther >= 0)
    {
        if (nOther == nValue)
            return nSlot;
        ++nProbe;
        nSlot = (nSlot + nProbe) & nMask;
        nOther = pSlots[nSlot];
    }
    pSlots[nSlot] = nValue;
    ++nUsed;
    return nSlot;
}
inline void Zero_140775600(int* p) { *p = 0; }
// Finds a text among the shared names, or adds it. A name is its place there; the empty text is 0.
// 0x0000000140775600
void sub_140775600(int* pOut, const char* pText, unsigned int nLength)
{
    if (!pText or !*pText)
    {
        *pOut = 0;
        return;
    }
    Names_140775600* const pNames = g_0000000141CF8E20;
    if (nLength == 0)
        nLength = static_cast<unsigned int>(strlen(pText));
    Key_140776040 tKey = { pText, nLength };
    AcquireSRWLockShared(&pNames->pLock);
    int nFound = pNames->Find(tKey);
    ReleaseSRWLockShared(&pNames->pLock);
    if (nFound == g_0000000141C48F60)
    {
        AcquireSRWLockExclusive(&pNames->pLock);
        nFound = pNames->Find(tKey);
        if (nFound == g_0000000141C48F60)
        {
            const int nNew = pNames->nNext.fetch_add(1);
            if (reinterpret_cast<Array_140775B00*>(&pNames->ppPages)->Reserve(nNew + 1))
            {
                unsigned long long nWide = static_cast<unsigned int>(nNew);
                const unsigned long long& nAt = nWide;
                {
                    Ref_140775600 tNew(Ref_140775600::Make(pText, nLength));
                    Ref_140775600& tTo = pNames->At(nAt).tText;
                    Shared_00000001405A5060* const pOld = tTo.pShared;
                    tTo.pShared = tNew.pShared;
                    tNew.pShared = pOld;
                    sub_00000001405AD780(&tNew, nullptr);
                    tNew.Leave();
                    tNew.pShared = nullptr;
                }
                const unsigned int nHash = sub_00000001407762A0(pText, nLength, nLength);
                pNames->At(nAt).nHash = nHash;
                if (pNames->Insert(nNew) != static_cast<unsigned int>(g_0000000141C48F60))
                    nFound = nNew;
            }
        }
        ReleaseSRWLockExclusive(&pNames->pLock);
        const int nNone = 0;
        nFound = nFound != g_0000000141C48F60 ? nFound : nNone;
    }
    *pOut = nFound;
}
