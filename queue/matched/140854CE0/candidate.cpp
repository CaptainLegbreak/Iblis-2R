// Median of three strings (by strcmp order): returns whichever of the three string pointers sits in the middle.
// non-original: strcmp's comparison loop
inline int StrCmp_140854CE0(const char* szLeft, const char* szRight)
{
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_nLeft { int value; };
    Holder_nLeft t_nLeft;
    t_nLeft.value = (unsigned char)*szLeft++; int nLeft = t_nLeft.value;
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_nRight { int value; };
    Holder_nRight t_nRight;
    t_nRight.value = (unsigned char)*szRight++; int nRight = t_nRight.value;
    while (nLeft && nLeft == nRight)
    {
        nLeft = (unsigned char)*szLeft++;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft - nRight;
}

struct Less_140854CE0
{
    bool operator()(const char* const& szLeft, const char* const& szRight) const
    {
        return StrCmp_140854CE0(szLeft, szRight) < 0;
    }
};

// 0x0000000140854CE0
const char** sub_0000000140854CE0(const char** pFirst, const char** pMid, const char** pLast, Less_140854CE0 _Pred)
{
    if (_Pred(*pFirst, *pMid))
    {
        if (_Pred(*pMid, *pLast))
            return pMid;
        if (_Pred(*pFirst, *pLast))
            return pLast;
        return pFirst;
    }
    if (_Pred(*pFirst, *pLast))
        return pFirst;
    if (_Pred(*pMid, *pLast))
        return pLast;
    return pMid;
}
