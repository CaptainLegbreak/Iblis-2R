// Converts UTF-32 code points to UTF-16 units. The state keeps a pending low surrogate, a partial sequence, a
// replacement still to write and whether the source advances after it. With bit 0 of the flags set, an invalid code
// point is replaced by U+FFFD; otherwise conversion stops on it.
// Returns 0 when the source is used up, 1 or 2 when a unit is pending or the output is full, 3 on an invalid point.
int sub_0000000140B4FAA0(unsigned nCode, unsigned short* pOut, unsigned* pState);   // 0x0000000140B4FAA0

struct Source_140669670
{
    const unsigned* pCur;           // 0x00
    const unsigned* pEnd;           // 0x08
};

struct Target_140669670
{
    unsigned short* pCur;           // 0x00
    unsigned short* pEnd;           // 0x08
};

struct State_140669670
{
    unsigned nCode : 24;
    unsigned nSurrogate : 2;
    unsigned nPartial : 2;
    unsigned nUnused : 2;
    unsigned bReplace : 1;
    unsigned bAdvance : 1;
};

// 0x0000000140669670
int sub_0000000140669670(Source_140669670* pSource, Target_140669670* pTarget, State_140669670* pState, unsigned nFlags)
{
    int nResult;
    if (pState->nPartial)
        nResult = 1;
    else
        nResult = pState->nSurrogate ? 2 : 0;

    if (pState->bReplace)
    {
        bool bAdvance = pState->bAdvance;
        unsigned nReplacement = 0xFFFD;
        pState->bReplace = 0;
        pState->bAdvance = 0;
        Source_140669670 tReplacement = { &nReplacement, &nReplacement + 1 };
        int nSub = sub_0000000140669670(&tReplacement, pTarget, pState, nFlags);
        if (nSub != 0)
        {
            if (nSub != 3)
            {
                pState->bReplace = 1;
                pState->bAdvance = bAdvance;
            }
            return nSub;
        }
        if (bAdvance)
            ++pSource->pCur;
        nResult = 0;
    }

    while (pSource->pCur != pSource->pEnd)
    {
        pState->bAdvance = pState->nPartial == 0;
        State_140669670 tMarked = *pState;
        unsigned short nUnit;
        nResult = sub_0000000140B4FAA0(*pSource->pCur, &nUnit, (unsigned*)pState);
        if (nResult == 3)
        {
            if (!(nFlags & 1))
                return 3;
            bool bAdvance = pState->bAdvance;
            unsigned nReplacement = 0xFFFD;
            pState->bReplace = 0;
            pState->bAdvance = 0;
            Source_140669670 tReplacement = { &nReplacement, &nReplacement + 1 };
            int nSub = sub_0000000140669670(&tReplacement, pTarget, pState, nFlags);
            if (nSub != 0)
            {
                if (nSub != 3)
                {
                    pState->bReplace = 1;
                    pState->bAdvance = bAdvance;
                }
                return nSub;
            }
            if (bAdvance)
                ++pSource->pCur;
            nResult = 0;
            continue;
        }
        if (nResult != 1)
        {
            if (pTarget->pCur == pTarget->pEnd)
            {
                *pState = tMarked;
                return 2;
            }
            *pTarget->pCur++ = nUnit;
            if (nResult == 2)
                continue;
        }
        ++pSource->pCur;
    }
    return nResult;
}
