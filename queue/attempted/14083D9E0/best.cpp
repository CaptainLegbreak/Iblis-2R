// The STL heap's pop-hole step over a reversed range of handles with a 16-byte comparison functor (std::
// _Pop_heap_hole_by_index over reverse_iterator<unsigned int*>, with _Push_heap_by_index inlined; the functor is
// taken by value, so the push-up copies it).
struct Filter_000000014083CF80
{
    void* p00;
    void* p08;
};
bool sub_000000014083CF80(Filter_000000014083CF80* pThis, unsigned int nHandle, unsigned int nOther);   // 0x000000014083CF80

struct ReverseIt_14083D9E0
{
    unsigned int* pCurrent;

    unsigned int& operator*() const
    {
        unsigned int* pTemp = pCurrent;
        return *--pTemp;
    }

    ReverseIt_14083D9E0 operator+(long long nOffset) const
    {
        ReverseIt_14083D9E0 tResult = { pCurrent - nOffset };
        return tResult;
    }
};

static __forceinline void PushHeap_14083D9E0(ReverseIt_14083D9E0 first, long long nHole, long long nTop, unsigned int& nValue, Filter_000000014083CF80 tPred)
{
    for (long long nIdx = (nHole - 1) >> 1; nTop < nHole && sub_000000014083CF80(&tPred, *(first + (nIdx)), nValue); nIdx = (nHole - 1) >> 1)
    {
        *(first + (nHole)) = *(first + (nIdx));
        nHole = nIdx;
    }
    *(first + (nHole)) = nValue;
}

// 0x000000014083D9E0
void sub_000000014083D9E0(ReverseIt_14083D9E0 first, long long nHole, long long nBottom, unsigned int& nValue, Filter_000000014083CF80 tPred)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (sub_000000014083CF80(&tPred, *(first + (nIdx)), *(first + (nIdx - 1))))
            --nIdx;
        *(first + (nHole)) = *(first + (nIdx));
        nHole = nIdx;
    }

    if (nIdx == nBottom)
    {
        *(first + (nHole)) = *(first + (nBottom - 1));
        nHole = nBottom - 1;
    }

    PushHeap_14083D9E0(first, nHole, nTop, nValue, tPred);
}
