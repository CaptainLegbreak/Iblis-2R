struct sub_0000000141582234_Source { const char* p; char** ppEnd; };
long parse_integer(void* pPtd, sub_0000000141582234_Source* pSource, int nBase, bool bSigned);   // 0x0000000141575884

// 0x0000000141582260
long sub_0000000141582260(const char* pString, char** ppEnd, int nBase)
{
    sub_0000000141582234_Source source;
    source.p = pString;
    source.ppEnd = ppEnd;
    if (ppEnd)
        *ppEnd = (char*)pString;
    return parse_integer(0, &source, nBase, false);
}
