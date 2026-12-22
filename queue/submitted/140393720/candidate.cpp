unsigned char sub_0000000140393590(unsigned char nType, void* pFirst, int nValue, void* pSecond);   // 0x0000000140393590
// iblis: differs this unit's own view of the types; same registers and sizes
unsigned char SKILLS_RemoveStateAndRefreshPassives(unsigned char nType, void* pFirst, int nValue, void* pSecond);   // 0x00000001403AEE60
// iblis: differs this unit's own view of the types; same registers and sizes

// Tries the first handler and falls back to the second when it declines.
// 0x0000000140393720
unsigned char sub_0000000140393720(unsigned char nType, void* pFirst, int nValue, void* pSecond)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, nValue]() mutable -> unsigned char
    {
        auto& nValue2 = nValue;
        unsigned char nResult = sub_0000000140393590(nType, pFirst, nValue2, pSecond);
        if (nResult)
            return nResult;
        return SKILLS_RemoveStateAndRefreshPassives(nType, pFirst, nValue2, pSecond);
    }();
}
