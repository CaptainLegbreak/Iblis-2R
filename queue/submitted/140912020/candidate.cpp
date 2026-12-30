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
struct Entry_140912020
{
    int nNumber;                            // 0x00
    unsigned int nSlot;                     // 0x04
    int nOwner;                             // 0x08
    bool bPinned;                           // 0x0C
    bool bReleased;                         // 0x0D

    __forceinline Entry_140912020(unsigned int nSlotIndex, int nNew, int nFor, bool bStays) : nNumber(nNew), nSlot(nSlotIndex), nOwner(nFor), bPinned(bStays), bReleased(false) {}
};
struct Vector_1409124C0
{
    Element_1409124C0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void PushBack(const Element_1409124C0* pValue);   // 0x00000001409124C0
};
struct Entries_140912020 : Vector_1409124C0
{
    __forceinline Entry_140912020* begin() { return reinterpret_cast<Entry_140912020*>(pData); }
    __forceinline Entry_140912020* end() { return begin() + nSize; }
    __forceinline Entry_140912020* Erase(Entry_140912020* p)
    {
        Entry_140912020* pNext = p + 1;
        memmove(p, pNext, (end() - pNext) * sizeof(Entry_140912020));
        --nSize;
        return p;
    }
    __forceinline void Add(const Entry_140912020& t) { PushBack(reinterpret_cast<const Element_1409124C0*>(&t)); }
};
struct Bits_140912020
{
    unsigned long long aWords[16];          // 0x00

    __forceinline bool Test(unsigned long long n) const { return (aWords[n / 64] & (1ull << (n % 64))) != 0; }
    __forceinline Bits_140912020& Set(unsigned long long n, bool bValue = true)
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
struct Lock_140912020
{
    _RTL_SRWLOCK* pLock;                    // 0x00

    __forceinline Lock_140912020(_RTL_SRWLOCK* p) { AcquireSRWLockExclusive(p); pLock = p; }
    __forceinline ~Lock_140912020() { ReleaseSRWLockExclusive(pLock); }
};
// What a slot holds, as it is when nobody uses it.
struct alignas(16) Vec_140912020
{
    float x, y, z, w;
};
struct Flag_140912020
{
    unsigned char a[1];                     // 0x00

    __forceinline Flag_140912020() : a() {}
};
struct alignas(16) Item_140912020
{
    Vec_140912020 v00;                      // 0x00
    Vec_140912020 v10;                      // 0x10
    Vec_140912020 v20;                      // 0x20
    Flag_140912020 n30;                     // 0x30
    Flag_140912020 n31;
    Flag_140912020 n32;
    Flag_140912020 n33;
    Flag_140912020 n34;
    Flag_140912020 n35;
    Flag_140912020 n36;
    Flag_140912020 n37;
    Flag_140912020 n38;
    Flag_140912020 n39;
    Flag_140912020 n3A;
    Flag_140912020 n3B;
    Flag_140912020 n3C;
    Flag_140912020 n3D;
    Vec_140912020 v40;                      // 0x40
    Vec_140912020 v50;                      // 0x50
    Vec_140912020 v60;                      // 0x60

    __forceinline void Reset() { *this = Item_140912020(); }
};
struct Pool_140912020
{
    void* p00;                              // 0x00000
    unsigned long long tLock;               // 0x00008
    Item_140912020 aItems[0x400];           // 0x00010
    Bits_140912020 tUsed;                   // 0x1C010
    int aOwners[0x400];                     // 0x1C090
    Entries_140912020 tEntries;             // 0x1D090
    Element_1409124C0 aOwnEntries[0x400];   // 0x1D0A8
    unsigned int nFirstFree;                // 0x210A8
    int nNextNumber;                        // 0x210AC
    int nPinned;                            // 0x210B0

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
    bool Take(unsigned int* __restrict pSlot, int* __restrict pNumber, int nOwner, bool bPinned);   // 0x0000000140912020
};

// non-original: __restrict, the link saw that the only caller (0x1409117E0) passes two locals of its own
// 0x0000000140912020
bool Pool_140912020::Take(unsigned int* __restrict pSlot, int* __restrict pNumber, int nOwner, bool bPinned)
{
    Lock_140912020 tGuard(reinterpret_cast<_RTL_SRWLOCK*>(&tLock));
    *pSlot = nFirstFree;
    if (!IsSlot(*pSlot))
    {
        Entry_140912020* p = tEntries.begin();
        while (p != tEntries.end())
        {
            Entry_140912020* pEntry = p;
            if (!pEntry->bPinned)
            {
                *pSlot = pEntry->nSlot;
                p = tEntries.Erase(p);
                break;
            }
            ++p;
        }
    }
    if (!IsSlot(*pSlot))
    {
        *pSlot = 0xFFFFFFFF;
        *pNumber = -1;
        return false;
    }
    aItems[*pSlot].Reset();
    tUsed.Set(*pSlot);
    aOwners[*pSlot] = nOwner;
    *pNumber = nNextNumber++;
    tEntries.Add(Entry_140912020(*pSlot, *pNumber, nOwner, bPinned));
    FindFree();
    if (bPinned)
        ++nPinned;
    return true;
}
