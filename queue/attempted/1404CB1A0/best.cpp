// The STL's merge (VS2017 _Merge_unchecked) over two sorted ranges of object pointers into dest, ordered by the
// 64-bit key at +0x130 (larger first), then by the name at +0x10; the tails are copied with memcpy.
#include <string.h>

struct Object_1404CB1A0
{
    char unk0x00[0x10];
    char szName[0x130 - 0x10];              // 0x10
    unsigned long long nKey;                // 0x130
};

// non-original: strcmp's comparison loop
inline int StrCmp_1404CB1A0(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    int nRight = (unsigned char)*szRight++;
    while (nLeft && nLeft == nRight)
    {
        nLeft = (unsigned char)*szLeft++;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft - nRight;
}

struct Order_1404CB1A0
{
    bool operator()(const Object_1404CB1A0* const& pLeft, const Object_1404CB1A0* const& pRight) const
    {
        if (pLeft->nKey != pRight->nKey)
            return pLeft->nKey >= pRight->nKey;
        return StrCmp_1404CB1A0(pLeft->szName, pRight->szName) < 0;
    }
};

template <class T> inline T** Copy_1404CB1A0(T** pFirst, T** pLast, T** pDest)
{
    const unsigned long long nCount = pLast - pFirst;
    memcpy(pDest, pFirst, nCount * sizeof(T*));
    return pDest + nCount;
}

// 0x00000001404CB1A0
Object_1404CB1A0** sub_00000001404CB1A0(Object_1404CB1A0** _First1, Object_1404CB1A0** _Last1, Object_1404CB1A0** _First2, Object_1404CB1A0** _Last2, Object_1404CB1A0** _Dest, Order_1404CB1A0 _Pred)
{
    if (_First1 != _Last1 && _First2 != _Last2)
    {
        for (;;)
        {
            if (_Pred(*_First2, *_First1))
            {
                *_Dest = *_First2;
                ++_Dest;
                if (++_First2 == _Last2)
                    break;
            }
            else
            {
                *_Dest = *_First1;
                ++_Dest;
                if (++_First1 == _Last1)
                    break;
            }
        }
    }
    _Dest = Copy_1404CB1A0(_First1, _Last1, _Dest);
    return Copy_1404CB1A0(_First2, _Last2, _Dest);
}
