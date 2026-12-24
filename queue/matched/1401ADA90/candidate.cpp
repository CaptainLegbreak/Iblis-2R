// iblis: std:c++17
#include <intrin.h>

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};
struct Handle_14090FB40
{
    void* pObject;                             // 0x00
    RefCount_0000000140847080* pControl;       // 0x08

    void CopyFrom(const Handle_14090FB40& tOther)
    {
        pObject = tOther.pObject;
        pControl = tOther.pControl;
        if (pControl) { if (!AddUse(pControl)) pObject = nullptr; }
    }
    Handle_14090FB40& operator=(const Handle_14090FB40& tOther);   // 0x00000001401ADFB0

    static bool AddUse(RefCount_0000000140847080* p)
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
struct Entry_1401ADF30
{
    Handle_14090FB40 tShared;                  // 0x00
    int n10;                                   // 0x10
    void* p14;                                 // 0x14
    struct { float x, y; } t1C;                // 0x1C
    int n24;                                   // 0x24
    int n28;                                   // 0x28
    int n2C;                                   // 0x2C
    int n30;                                   // 0x30

    void CopyFrom(const Entry_1401ADF30& tOther)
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
struct Gap_1401ADC60
{
    Entry_1401ADF30* pFirst;                   // 0x00
    Entry_1401ADF30* pAssign;                  // 0x08
    Entry_1401ADF30* pLast;                    // 0x10
};
struct Vector_1401ADC60
{
    Gap_1401ADC60 InsertGap(Entry_1401ADF30* pPosition, unsigned long long n);   // 0x00000001401ADC60
};

// Destroys a range of entries, dropping each one's shared reference.
void sub_00000001401ADEB0(Entry_1401ADF30* pFirst, Entry_1401ADF30* pLast);   // 0x00000001401ADEB0
// iblis: differs the same 0x34-byte entry, under the name its move function gave it
extern Entry_1401ADF30* g_00000001419EBAE0;    // 0x00000001419EBAE0
// iblis: differs the array's element type is known here (0x34 bytes, moved by 0x1401ADF30)
extern unsigned long long g_00000001419EBAE8;  // 0x00000001419EBAE8

inline Entry_1401ADF30* MoveRange(Entry_1401ADF30* pFrom, Entry_1401ADF30* pLast, Entry_1401ADF30* pTo)
{
    for (; pFrom != pLast; ++pFrom, ++pTo)
        *pTo = *pFrom;
    return pTo;
}

// The array's own erase of [pFirst, pLast): moves what follows down and destroys the rest.
inline void EraseRange(Entry_1401ADF30* pFirst, Entry_1401ADF30* pLast)
{
    if (pFirst != pLast)
    {
        Entry_1401ADF30* pEnd = MoveRange(pLast, g_00000001419EBAE0 + g_00000001419EBAE8, pFirst);
        sub_00000001401ADEB0(pEnd, g_00000001419EBAE0 + g_00000001419EBAE8);
        g_00000001419EBAE8 = pEnd - g_00000001419EBAE0;
    }
}

// Resizes the array; new elements are copies of tValue. The link filled in the array's address: this is its only one.
// 0x00000001401ADA90
void sub_00000001401ADA90(Vector_1401ADC60* pThis, unsigned long long nSize, const Entry_1401ADF30& tValue)
{
    if (nSize < g_00000001419EBAE8)
    {
        EraseRange(g_00000001419EBAE0 + nSize, g_00000001419EBAE0 + g_00000001419EBAE8);
    }
    else if (nSize > g_00000001419EBAE8)
    {
        const Gap_1401ADC60 tGap = pThis->InsertGap(g_00000001419EBAE0 + g_00000001419EBAE8, nSize - g_00000001419EBAE8);
        Entry_1401ADF30* pTo = tGap.pFirst;
        Entry_1401ADF30* pAssign = tGap.pAssign;
        for (long long n = pAssign - pTo; n > 0; --n, ++pTo)
            *pTo = tValue;
        for (; pAssign != tGap.pLast; ++pAssign)
            pAssign->CopyFrom(tValue);
    }
}
