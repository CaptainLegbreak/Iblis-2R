struct Less_1407B9510;
struct Record_1407B9060
{
    char aPad000[8];
    bool bUnk08;                            // 0x008
    char aPad009[7];
    const char* szName;                     // 0x010
    char aPad018[0x168];
    int nType;                              // 0x180
    unsigned int nCode;                     // 0x184
    bool bHasCode;                          // 0x188

    unsigned int GetCode() const { return bHasCode ? nCode : 0; }
};
int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond);   // 0x0000000140BC5FB0

__forceinline bool IsNameLess(const Record_1407B9060& tLeft, const Record_1407B9060& tRight)
{
    return sub_0000000140BC5FB0(tLeft.szName, tRight.szName) < 0;
}
// Records of one kind go before the others, and by name within it.
template<class F> __forceinline bool IsLessBy(F bLeft, F bRight, const Record_1407B9060& tLeft, const Record_1407B9060& tRight)
{
    if (bLeft != bRight)
        return (bLeft | !bRight) != 0;
    return IsNameLess(tLeft, tRight);
}
__forceinline bool IsLessByType(const Record_1407B9060& tLeft, const Record_1407B9060& tRight)
{
    if (tLeft.nType != tRight.nType)
        return tLeft.nType >= tRight.nType;
    return IsNameLess(tLeft, tRight);
}

// Orders two records: the ones with the code 'OSI' first, then those of type 3 that are marked, then by type and name.
// 0x00000001407B8C10
bool IsLess(const Less_1407B9510* pLess, const Record_1407B9060& tLeft, const Record_1407B9060& tRight)
{
    const bool bLeftOsi = tLeft.GetCode() == 'OSI';
    const bool bRightOsi = tRight.GetCode() == 'OSI';
    if (bLeftOsi || bRightOsi)
    {
        if (bLeftOsi && bRightOsi)
            return IsLessByType(tLeft, tRight);
        return IsLessBy(bLeftOsi, bRightOsi, tLeft, tRight);
    }
    const int bLeft = tLeft.bUnk08 && tLeft.nType == 3 ? 1 : 0;
    const int bRight = tRight.bUnk08 && tRight.nType == 3 ? 1 : 0;
    if (bLeft || bRight)
        return IsLessBy(bLeft, bRight, tLeft, tRight);
    return IsLessByType(tLeft, tRight);
}
