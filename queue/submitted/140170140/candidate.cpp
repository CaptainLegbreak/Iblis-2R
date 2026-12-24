// iblis: std:c++17
#include <intrin.h>

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};
struct Handle_14089E520
{
    void* pObject;                             // 0x00
    RefCount_00000001407D5F40* pControl;       // 0x08

    void CopyFrom(const Handle_14089E520& tOther)
    {
        pObject = tOther.pObject;
        pControl = tOther.pControl;
        if (pControl) { if (!AddUse(pControl)) pObject = nullptr; }
    }
    Handle_14089E520& operator=(const Handle_14089E520& tOther);   // 0x0000000140170660

    static bool AddUse(RefCount_00000001407D5F40* p)
    {
        long nUses = p->nUses;
        while (nUses)
        {
            const long nOld = _InterlockedCompareExchange(&p->nUses, nUses + 1, nUses);
            if (nOld == nUses)
                return true;
            nUses = nOld;
        }
        return false;
    }
};

#pragma pack(push, 4)
struct Entry_1401705E0
{
    Handle_14089E520 tShared;                  // 0x00
    int n10;                                   // 0x10
    void* p14;                                 // 0x14
    struct { float x, y; } t1C;                // 0x1C
    int n24;                                   // 0x24
    int n28;                                   // 0x28
    int n2C;                                   // 0x2C
    int n30;                                   // 0x30

    void CopyFrom(const Entry_1401705E0& tOther)
    {
        tShared.CopyFrom(tOther.tShared);
        n10 = tOther.n10;
        p14 = tOther.p14;
        t1C = tOther.t1C;
        n24 = tOther.n24;
        n28 = tOther.n28;
        n2C = tOther.n2C;
        n30 = tOther.n30;
    }
};
#pragma pack(pop)


// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140170310
{
    Entry_1401705E0* pFirst;                   // 0x00
    Entry_1401705E0* pAssign;                  // 0x08
    Entry_1401705E0* pLast;                    // 0x10
};
struct Vector_140170310
{
    Gap_140170310 InsertGap(Entry_1401705E0* pPosition, unsigned long long n);   // 0x0000000140170310
};

// Destroys a range of entries, dropping each one's shared reference.
void sub_0000000140170560(Entry_1401705E0* pFirst, Entry_1401705E0* pLast);   // 0x0000000140170560
// iblis: differs the same 0x34-byte entry, under the name its move function gave it
extern Entry_1401705E0* g_00000001418FCA70;    // 0x00000001418FCA70
// iblis: differs the array's element type is known here (0x34 bytes, moved by 0x1401705E0)
extern unsigned long long g_00000001418FCA78;  // 0x00000001418FCA78

inline Entry_1401705E0* MoveRange(Entry_1401705E0* pFrom, Entry_1401705E0* pLast, Entry_1401705E0* pTo)
{
    for (; pFrom != pLast; ++pFrom, ++pTo)
        *pTo = *pFrom;
    return pTo;
}

// The array's own erase of [pFirst, pLast): moves what follows down and destroys the rest.
inline void EraseRange(Entry_1401705E0* pFirst, Entry_1401705E0* pLast)
{
    if (pFirst != pLast)
    {
        Entry_1401705E0* pEnd = MoveRange(pLast, g_00000001418FCA70 + g_00000001418FCA78, pFirst);
        sub_0000000140170560(pEnd, g_00000001418FCA70 + g_00000001418FCA78);
        g_00000001418FCA78 = pEnd - g_00000001418FCA70;
    }
}

// Resizes the array; new elements are copies of tValue. The link filled in the array's address: this is its only one.
// 0x0000000140170140
void sub_0000000140170140(Vector_140170310* pThis, unsigned long long nSize, const Entry_1401705E0& tValue)
{
    if (nSize < g_00000001418FCA78)
    {
        EraseRange(g_00000001418FCA70 + nSize, g_00000001418FCA70 + g_00000001418FCA78);
    }
    else if (nSize > g_00000001418FCA78)
    {
        const Gap_140170310 tGap = pThis->InsertGap(g_00000001418FCA70 + g_00000001418FCA78, nSize - g_00000001418FCA78);
        Entry_1401705E0* pTo = tGap.pFirst;
        Entry_1401705E0* pAssign = tGap.pAssign;
        for (long long n = pAssign - pTo; n > 0; --n, ++pTo)
            *pTo = tValue;
        for (; pAssign != tGap.pLast; ++pAssign)
            pAssign->CopyFrom(tValue);
    }
}
