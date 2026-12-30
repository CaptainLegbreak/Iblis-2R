// Takes a slot of a pool of 1,024: the first free one or, when there is none, the first released one that isn't pinned.
// Gives the slot and its new number, marks it used by the owner, and moves the first free one on.
// iblis: std:c++17
#include <cstring>

struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Element_1409124C0
{
    unsigned long long a[2];
};
// A slot that was given out: its number, which slot, for whom and whether it stays.
struct Entry_1409122D0
{
    int nNumber;                            // 0x00
    unsigned int nSlot;                     // 0x04
    int nOwner;                             // 0x08
    bool bPinned;                           // 0x0C
    bool bReleased;                         // 0x0D

    __forceinline Entry_1409122D0(unsigned int nSlotIndex, int nNew, int nFor, bool bStays) : nNumber(nNew), nSlot(nSlotIndex), nOwner(nFor), bPinned(bStays), bReleased(false) {}
};
struct Vector_1409124C0
{
    Element_1409124C0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void PushBack(const Element_1409124C0* pValue);   // 0x00000001409124C0
};
struct Entries_1409122D0 : Vector_1409124C0
{
    __forceinline Entry_1409122D0* begin() { return reinterpret_cast<Entry_1409122D0*>(pData); }
    __forceinline Entry_1409122D0* end() { return begin() + nSize; }
    __forceinline Entry_1409122D0* Erase(Entry_1409122D0* p)
    {
        Entry_1409122D0* pNext = p + 1;
        memmove(p, pNext, (end() - pNext) * sizeof(Entry_1409122D0));
        --nSize;
        return p;
    }
    __forceinline void Add(const Entry_1409122D0& t) { PushBack(reinterpret_cast<const Element_1409124C0*>(&t)); }
};
struct Bits_1409122D0
{
    unsigned long long aWords[16];          // 0x00

    __forceinline bool Test(unsigned long long n) const { return (aWords[n / 64] & (1ull << (n % 64))) != 0; }
    __forceinline Bits_1409122D0& Set(unsigned long long n, bool bValue = true)
    {
        const unsigned long long nWord = n / 64;
        const unsigned long long nMask = 1ull << (n % 64);
        if (bValue)
            aWords[nWord] |= nMask;
        else
            aWords[nWord] &= ~nMask;
        return *this;
    }
};
struct Lock_1409122D0
{
    _RTL_SRWLOCK* pLock;                    // 0x00

    __forceinline Lock_1409122D0(_RTL_SRWLOCK* p) { AcquireSRWLockExclusive(p); pLock = p; }
    __forceinline ~Lock_1409122D0() { ReleaseSRWLockExclusive(pLock); }
};
// What a slot holds, as it is when nobody uses it.
struct Item_1409122D0
{
    float f00 = 0.0f, f04 = 0.0f, f08 = 0.0f;                    // 0x00
    float f0C = 191.0f, f10 = 191.0f, f14 = 191.0f, f18 = 191.0f;               // 0x0C
    float f1C = 1.0f;                              // 0x1C
    float f20 = 4.0f;                              // 0x20
    unsigned short aScale[2];               // 0x24
    int n28 = -1;                                // 0x28
    bool b2C = false, b2D = false, b2E = false, b2F = false;                     // 0x2C

    __forceinline Item_1409122D0()
    {
        const float aFull[2] = { 1.0f, 1.0f };
        for (int i = 0; i < 2; ++i)
            aScale[i] = static_cast<unsigned short>(static_cast<int>(aFull[i] * 65535.0f));
    }
};
struct Pool_1409122D0
{
    void* p00;                              // 0x00000
    unsigned long long tLock;               // 0x00008
    Item_1409122D0 aItems[0x400];             // 0x00010
    Bits_1409122D0 tUsed;
    int aOwners[0x400];
    Entries_1409122D0 tEntries;
    Element_1409124C0 aOwnEntries[0x400];
    unsigned int nFirstFree;
    int nNextNumber;
    int nPinned;

    __forceinline bool IsSlot(unsigned int n) const { return n < 0x400; }
    __forceinline bool IsTaken(unsigned int n) const { return tUsed.Test(n) || aOwners[n] != -1; }
    __forceinline void FindFree()
    {
        if (nFirstFree >= 0x400)
            return;
        do
        {
            ++nFirstFree;
        } while (nFirstFree < 0x400 && IsTaken(nFirstFree));
    }
};

// 0x00000001409122D0
bool sub_00000001409122D0(Pool_1409122D0* pPool, unsigned int* pSlot, int* pNumber, int nOwner, bool bPinned)
{
    Lock_1409122D0 tLock(reinterpret_cast<_RTL_SRWLOCK*>(&pPool->tLock));
    *pSlot = pPool->nFirstFree;
    if (!pPool->IsSlot(*pSlot))
    {
        Entry_1409122D0* p = pPool->tEntries.begin();
        while (p != pPool->tEntries.end())
        {
            Entry_1409122D0* pEntry = p;
            if (!pEntry->bPinned)
            {
                *pSlot = pEntry->nSlot;
                p = pPool->tEntries.Erase(p);
                break;
            }
            ++p;
        }
    }
    if (!pPool->IsSlot(*pSlot))
    {
        *pSlot = 0xFFFFFFFF;
        *pNumber = -1;
        return false;
    }
    pPool->aItems[*pSlot] = Item_1409122D0();
    pPool->tUsed.Set(*pSlot);
    pPool->aOwners[*pSlot] = nOwner;
    *pNumber = pPool->nNextNumber++;
    pPool->tEntries.Add(Entry_1409122D0(*pSlot, *pNumber, nOwner, bPinned));
    pPool->FindFree();
    if (bPinned)
        ++pPool->nPinned;
    return true;
}
