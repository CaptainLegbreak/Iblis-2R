#include <algorithm>
struct Object_1406587F0
{
    char aData[0x2E0];
    unsigned long long n2E0;
};
void sub_00000001406587F0(Object_1406587F0* pObject);   // 0x00000001406587F0
void sub_000000014065DEA0(Object_1406587F0* pTo, Object_1406587F0* pFrom);   // 0x000000014065DEA0
void sub_000000014065E150(Object_1406587F0* pTo, Object_1406587F0* pFrom);   // 0x000000014065E150

// A ring of at most 18 objects, stored in place with one free slot.
struct Ring_140663270
{
    static const unsigned long long kSlots = 0x13;

    unsigned long long nBegin;              // 0x00
    unsigned long long nEnd;                // 0x08
    Object_1406587F0 aSlots[kSlots];        // 0x10

    static unsigned long long Dist(unsigned long long nFrom, unsigned long long nTo) { return (nTo >= nFrom ? nTo : nTo + kSlots) - nFrom; }
    static unsigned long long DistRef(const unsigned long long& nFrom, const unsigned long long& nTo) { return (nTo >= nFrom ? nTo : nTo + kSlots) - nFrom; }
    unsigned long long Index(unsigned long long n) const { return (n >= nBegin ? n : n + kSlots) - nBegin; }
    unsigned long long Index2(unsigned long long n) const { if (n < nBegin) n += kSlots; return n - nBegin; }
    struct Iterator
    {
        Ring_140663270* pRing;              // 0x00
        unsigned long long nSlot;           // 0x08

        Object_1406587F0* operator->() const { return &pRing->aSlots[nSlot]; }
        unsigned long long Offset() const { return pRing->Index(nSlot); }
        Iterator Begin() const { Iterator it; it.pRing = pRing; it.nSlot = pRing->nBegin; return it; }
        unsigned long long Dist2(unsigned long long n) const { return (n >= nSlot ? n : n + kSlots) - nSlot; }
        bool operator<(const Iterator& t) const { return t.Offset() > Offset(); }
        bool operator>=(const Iterator& t) const { return Offset() >= t.Offset(); }
        bool operator!=(const Iterator& t) const { return nSlot != t.nSlot; }
        void Next() { const unsigned long long n = nSlot; nSlot = n == kSlots - 1 ? 0 : n + 1; }
        void Step() { ++nSlot; if (nSlot == kSlots) nSlot = 0; }
    };
    static unsigned long long Next(unsigned long long n) { return n == kSlots - 1 ? 0 : n + 1; }
    void MoveInto(unsigned long long nFrom, const unsigned long long nStop, unsigned long long& nTo)
    {
        for (; nFrom != nStop; nTo = Next(nTo), nFrom = Next(nFrom))
            sub_000000014065E150(&aSlots[nTo], &aSlots[nFrom]);
    }
    unsigned long long MoveTo(unsigned long long nFrom, const unsigned long long nStop, unsigned long long nTo)
    {
        for (; nFrom != nStop; nTo = Next(nTo), nFrom = Next(nFrom))
            sub_000000014065E150(&aSlots[nTo], &aSlots[nFrom]);
        return nTo;
    }
    static void Destroy(Iterator it, const unsigned long long nStop)
    {
        for (; it.nSlot != nStop; it.Step())
            sub_00000001406587F0(&it.pRing->aSlots[it.nSlot]);
    }
    Iterator End() { Iterator it; it.pRing = this; it.nSlot = nEnd; return it; }

    void Erase(Iterator tFirst, Iterator tLast);
};

// Removes the objects from tFirst up to tLast: moves the ones behind them down and destroys what is left over.
// 0x0000000140663270
void Ring_140663270::Erase(Iterator tFirst, Iterator tLast)
{
    if (tFirst.nSlot == tLast.nSlot)
        return;
    unsigned long long nTo = tFirst.nSlot; unsigned long long nFrom = tLast.nSlot;
    for (; nFrom != nEnd; nFrom = Next(nFrom), nTo = Next(nTo))
    {
        if (nTo == tLast.nSlot) break;
        sub_000000014065DEA0(&aSlots[nTo], &aSlots[nFrom]);
    }
    for (; nFrom != nEnd; nTo = Next(nTo), nFrom = Next(nFrom))
        sub_000000014065E150(&aSlots[nTo], &aSlots[nFrom]);
    Iterator tNew = {this, nTo};
    Destroy(!(tNew < tLast) ? tNew : tLast, nEnd);
    nEnd = nTo;
    if (nBegin == nEnd)
    {
        nEnd = 0;
        nBegin = 0;
    }
}
