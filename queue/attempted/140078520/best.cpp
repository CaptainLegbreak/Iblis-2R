// Writes the four flags (true, false, false, false) through 0x140078500 nCount times, chaining the writer.
struct Writer_140078520;
Writer_140078520* sub_0000000140078500(Writer_140078520* pWriter, const bool* pValue);   // 0x0000000140078500

// 0x0000000140078520
Writer_140078520* sub_0000000140078520(Writer_140078520* pWriter, bool bFirst, unsigned long long nCount)
{
    if (!nCount)
        return pWriter;
    bool bSecond = false;
    bool bThird = false;
    bool bFourth = false;
    pWriter = sub_0000000140078500(pWriter, &bFirst);
    pWriter = sub_0000000140078500(pWriter, &bSecond);
    pWriter = sub_0000000140078500(pWriter, &bThird);
    pWriter = sub_0000000140078500(pWriter, &bFourth);
    return sub_0000000140078520(pWriter, true, nCount - 1);
}
