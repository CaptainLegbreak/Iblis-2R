// The STL's _Pop_heap_hole_by_index (VS2017 form) for a heap of 16-byte (pointer, value) pairs ordered by the
// int at +0x1F8 of the pointed-to object, with _Push_heap_by_index inlined.
struct Object_140541090
{
    char unk0x000[0x1F8];
    int nKey;                               // 0x1F8
};

struct Pair_140541090
{
    Object_140541090* pObject;
    int nA; int nB; int nC; int nD;
};

struct Less_140541090
{
    bool operator()(Pair_140541090 tLeft, Pair_140541090 tRight) const
    {
        return tLeft.pObject->nKey < tRight.pObject->nKey;
    }
};

template <class _RanIt, class _Diff, class _Ty, class _Pr>
inline void _Push_heap_by_index(_RanIt _First, _Diff _Hole, _Diff _Top, _Ty&& _Val, _Pr _Pred)
{
    while (_Top < _Hole)
    {
        _Diff _Idx = (_Hole - 1) / 2;
        if (!_Pred(*(_First + _Idx), _Val))
            break;
        *(_First + _Hole) = *(_First + _Idx);
        _Hole = _Idx;
    }
    *(_First + _Hole) = (_Val);
}

// 0x0000000140541090
void sub_0000000140541090(Pair_140541090* _First, long long _Hole, long long _Bottom, Pair_140541090&& _Val, Less_140541090 _Pred)
{
    const long long _Top = _Hole;
    long long _Idx = 2 * _Hole + 2;

    for (; _Idx < _Bottom; _Idx = 2 * _Idx + 2)
    {
        if (_Pred(*(_First + _Idx), *(_First + (_Idx - 1))))
            --_Idx;
        *(_First + _Hole) = (*(_First + _Idx));
        _Hole = _Idx;
    }

    if (_Idx == _Bottom)
    {
        *(_First + _Hole) = (*(_First + (_Bottom - 1)));
        _Hole = _Bottom - 1;
    }

    _Push_heap_by_index(_First, _Hole, _Top, static_cast<Pair_140541090&&>(_Val), _Pred);
}
