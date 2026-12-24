struct IntVector_1413BB9A0
{
    void* pAllocator;                       // 0x00
    int* pBegin;                            // 0x08
    int* pEnd;                              // 0x10
};

// 0x00000001413BB9A0
bool sub_00000001413BB9A0(const IntVector_1413BB9A0& tLeft, const IntVector_1413BB9A0& tRight)
{
    const unsigned long long nCount = tLeft.pEnd - tLeft.pBegin;
    if (nCount != (unsigned long long)(tRight.pEnd - tRight.pBegin))
        return false;

    for (unsigned long long i = 0; i != nCount; ++i)
    {
        if (tLeft.pBegin[i] != tRight.pBegin[i])
            return false;
    }

    return true;
}
