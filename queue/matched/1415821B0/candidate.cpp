struct sub_0000000141582184_Source { const char* p; char** ppEnd; };
long parse_integer(void* pPtd, sub_0000000141582184_Source* pSource, int nBase, bool bSigned);   // 0x0000000141575F2C

// 0x00000001415821B0
long sub_00000001415821B0(const char* pString, char** ppEnd, int nBase)
{
    sub_0000000141582184_Source source;
    source.p = pString;
    source.ppEnd = ppEnd;
    if (ppEnd)
        *ppEnd = (char*)pString;
    return parse_integer(0, &source, nBase, false);
}
