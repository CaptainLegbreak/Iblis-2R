// MSVC's std::_Pop_heap_hole_by_index (with _Push_heap_by_index inlined), instantiated for 28-byte entries and the
// renderer's ordering of them.
// the rank of each kind below 3
extern const unsigned int g_0000000141763570[];   // 0x0000000141763570

struct Entry_140A1CAB0
{
    unsigned int nKey0;                     // 0x00
    unsigned int nKey1;                     // 0x04
    unsigned int nNumerator;                // 0x08
    unsigned int nDenominator;              // 0x0C
    int nGroup;                             // 0x10
    int nOrder;                             // 0x14
    int nKind;                              // 0x18
};

static inline float Ratio_140A1CAB0(const Entry_140A1CAB0& r)
{
    const unsigned int nNumerator = r.nNumerator;
    const unsigned int nDenominator = r.nDenominator;
    return nDenominator ? (float)nNumerator / (float)nDenominator : (float)nNumerator;
}

struct Less_140A1CAB0
{
    bool operator()(const Entry_140A1CAB0& a, const Entry_140A1CAB0& b) const
    {
        if (a.nGroup < b.nGroup)
            return true;
        if (a.nGroup > b.nGroup)
            return false;
        if (a.nKey0 < b.nKey0)
            return true;
        if (a.nKey0 > b.nKey0)
            return false;
        if (a.nKey1 < b.nKey1)
            return true;
        if (a.nKey1 > b.nKey1)
            return false;
        const float fA = Ratio_140A1CAB0(a);
        const float fB = Ratio_140A1CAB0(b);
        if (fA < fB)
            return true;
        if (fA > fB)
            return false;
        if (a.nKind < 3 && b.nKind < 3)
        {
            if (g_0000000141763570[a.nKind] < g_0000000141763570[b.nKind])
                return true;
            if (g_0000000141763570[a.nKind] > g_0000000141763570[b.nKind])
                return false;
        }
        return a.nOrder < b.nOrder;
    }
};

template <class _RanIt, class _Diff, class _Ty, class _Pr>
inline void _Push_heap_by_index(_RanIt _First, _Diff _Hole, _Diff _Top, _Ty&& _Val, _Pr _Pred)
{   // percolate _Hole to _Top or where _Val belongs, using _Pred
    for (_Diff _Idx = (_Hole - 1) >> 1;
        _Hole > _Top && _Pred(*(_First + _Idx), _Val);
        _Idx = (_Hole - 1) >> 1)
    {   // move _Hole up to parent
        *(_First + _Hole) = static_cast<_Ty&&>(*(_First + _Idx));
        _Hole = _Idx;
    }

    *(_First + _Hole) = static_cast<_Ty&&>(_Val);   // drop _Val into final hole
}

// 0x0000000140A1CAB0
void sub_0000000140A1CAB0(Entry_140A1CAB0* _First, long long _Hole, long long _Bottom, Entry_140A1CAB0&& _Val, Less_140A1CAB0 _Pred)
{   // percolate _Hole to _Bottom, then push _Val, using _Pred
    const long long _Top = _Hole;
    long long _Idx = 2 * _Hole + 2;

    for (; _Idx < _Bottom; _Idx = 2 * _Idx + 2)
    {   // move _Hole down to larger child
        if (_Pred(*(_First + _Idx), *(_First + (_Idx - 1))))
            --_Idx;
        *(_First + _Hole) = static_cast<Entry_140A1CAB0&&>(*(_First + _Idx));
        _Hole = _Idx;
    }

    if (_Idx == _Bottom)
    {   // only child at bottom, move _Hole down to it
        *(_First + _Hole) = static_cast<Entry_140A1CAB0&&>(*(_First + (_Idx - 1)));
        _Hole = _Idx - 1;
    }
    _Push_heap_by_index(_First, _Hole, _Top, static_cast<Entry_140A1CAB0&&>(_Val), _Pred);
}
