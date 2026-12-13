template <class T> inline const T& Min_14027FB30(const T& tLeft, const T& tRight)
{
    return (tRight < tLeft) ? tRight : tLeft;
}

struct ScrollState_14027FB30
{
    unsigned char pad00[0x5C];
    int nPosition;                          // 0x5C
    int nPrevPosition;                      // 0x60
    int nRange;                             // 0x64
    short nVisible;                         // 0x68
    unsigned char pad6A[0x128 - 0x6A];
    unsigned int dwFlags;                   // 0x128
};

// Scrolls by fAmount pages: remembers the old position, moves by that many visible rows,
// sets flag 0x8000000 when the view reaches the end, then clamps the position to [0, nRange - 1].
// 0x000000014027FB30
void sub_000000014027FB30(ScrollState_14027FB30* pThis, float fAmount)
{
    pThis->nPrevPosition = pThis->nPosition;
    pThis->nPosition += (int)((float)pThis->nVisible * fAmount);
    if (pThis->nPosition + pThis->nVisible < pThis->nRange)
        pThis->dwFlags &= ~0x8000000;
    else
        pThis->dwFlags |= 0x8000000;

    int nLast = pThis->nRange - 1;
    if (pThis->nPosition < 0)
        pThis->nPosition = 0;
    else
        pThis->nPosition = Min_14027FB30(pThis->nPosition, nLast);
}
