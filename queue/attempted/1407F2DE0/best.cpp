#include <string.h>

inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// A 0x58-byte entry: no id yet, an unknown name "???", the rest empty.
struct Entry_1407F2DE0
{
    int nId;                                // 0x00
    int n04;                                // 0x04
    char szName[0x30];                      // 0x08
    unsigned long long n38;                 // 0x38
    int n40;                                // 0x40
    unsigned long long n48;                 // 0x48
    unsigned long long n50;                 // 0x50

    Entry_1407F2DE0() : nId(-1), n04(0), n38(0), n40(0), n48(0), n50(0)
    {
        strncpy(szName, "???", sizeof(szName) - 1);
        szName[sizeof(szName) - 1] = 0;
    }
};

// A growable array that keeps its first elements inside itself (the count's top bit: the elements are on the heap).
struct SmallArray_1407F2DE0
{
    struct Heap
    {
        Entry_1407F2DE0* pElements;         // 0x08
        unsigned int nCapacity;             // 0x10
    };

    unsigned int nCountAndFlag;             // 0x00
    union
    {
        Heap tHeap;                         // 0x08
        unsigned char aInline[1 * sizeof(Entry_1407F2DE0) + 3];
    };

    __forceinline Entry_1407F2DE0* Inline() { return (Entry_1407F2DE0*)(((unsigned long long)aInline + 3) & ~3ull); }
    __forceinline Entry_1407F2DE0* Elements() { return (nCountAndFlag & 0x80000000) ? tHeap.pElements : Inline(); }

    bool sub_00000001407F2F30(unsigned int nNew);   // 0x00000001407F2F30

    __forceinline bool SetCount(unsigned int nNew)
    {
        unsigned int nOld = nCountAndFlag;
        unsigned int nCount = nOld & 0x7FFFFFFF;
        if (nCount < nNew)
        {
            bool bHeap = (nOld >> 31) != 0;
            if (bHeap)
            {
                unsigned int nCapacity = tHeap.nCapacity;
                unsigned int nGrow;
                if (!nCapacity)
                    nGrow = nNew;
                else if (nCapacity < nNew)
                    nGrow = nNew + 8;
                else
                    goto Construct;
                if (!sub_00000001407F2F30(nGrow))
                    return false;
            }
        Construct:
            Entry_1407F2DE0* pElements = Elements();
            for (long long i = nCount; i < (long long)nNew; ++i)
                new (&pElements[i]) Entry_1407F2DE0;
        }
        nCountAndFlag = (nCountAndFlag & 0x80000000) | nNew;
        return true;
    }

    bool SetCountToOne();
};

// SetCount(1), as link-time code generation specialised it.
// 0x00000001407F2DE0
bool SmallArray_1407F2DE0::SetCountToOne()
{
    return SetCount(1);
}
