// Appends a 16-byte value to a small array that keeps up to 16 in place and moves to the heap (top bit of the count)
// when it grows by half again plus 8; returns the new value's index, or the invalid index when it can't grow.
#include <new>

extern int g_0000000141D38140;   // 0x0000000141D38140

struct Index_00000001407F3850
{
    int nValue;

    Index_00000001407F3850() {}
    Index_00000001407F3850(int nIndex) : nValue(nIndex) {}
};

struct Value_00000001407F3850
{
    void* p00 = nullptr;
    void* p08 = nullptr;

    Value_00000001407F3850(const Value_00000001407F3850& tOther)
    {
        p08 = tOther.p08;
        p00 = tOther.p00;
    }
};

struct Tag_00000001407F3850 {};
// the engine's placement form: a non-throwing allocation function, so the compiler checks its result
inline void* operator new(size_t, void* p, Tag_00000001407F3850) noexcept { return p; }
inline void operator delete(void*, void*, Tag_00000001407F3850) noexcept {}

struct Array_00000001407F3850
{
    unsigned int nCount;         // 0x00  top bit: pHeap holds the values
    unsigned int nPad04;
    union
    {
        struct
        {
            Value_00000001407F3850* pHeap;   // 0x08
            unsigned int nCapacity;          // 0x10
        };
        unsigned char aInline[0x107];        // 0x08
    };

    unsigned int Size() const
    {
        return nCount & 0x7FFFFFFF;
    }

    bool OnHeap() const
    {
        return (nCount & 0x80000000) != 0;
    }

    Value_00000001407F3850* Data()
    {
        if (nCount & 0x80000000)
            return pHeap;
        return reinterpret_cast<Value_00000001407F3850*>((reinterpret_cast<unsigned long long>(aInline) + 7) & ~7ull);
    }

    unsigned int Capacity() const
    {
        struct { unsigned int v; } nResultHeld;   // non-original: a one-member struct decides the register
    nResultHeld.v = 16;
        if (OnHeap())
            nResultHeld.v = nCapacity;
        return nResultHeld.v;
    }

    void SetCount(unsigned int nNew)
    {
        nCount = (nCount & 0x80000000) | nNew;
    }

    bool sub_00000001407F3920(unsigned int nCapacityNeeded);   // 0x00000001407F3920

    Index_00000001407F3850 sub_00000001407F3850(const Value_00000001407F3850& tValue);
};

// 0x00000001407F3850
Index_00000001407F3850 Array_00000001407F3850::sub_00000001407F3850(const Value_00000001407F3850& tValue)
{
    unsigned int nIndex = Size();
    if (nIndex >= Capacity())
    {
        unsigned int nNeed = nIndex + 1;
        if (nNeed > 16 || OnHeap())
        {
            unsigned int nNew = nNeed + (nNeed >> 1) + 8;
            if (nNew < nNeed || !sub_00000001407F3920(nNew))
                return Index_00000001407F3850(g_0000000141D38140);
        }
    }
    SetCount(nIndex + 1);
    new (Data() + nIndex, Tag_00000001407F3850()) Value_00000001407F3850(tValue);
    return Index_00000001407F3850(nIndex);
}
