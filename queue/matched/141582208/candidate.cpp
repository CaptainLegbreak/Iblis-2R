struct sub_00000001415821DC_Source { const char* p; char** ppEnd; };
long parse_integer(void* pPtd, sub_00000001415821DC_Source* pSource, int nBase, bool bSigned);   // 0x0000000141575580

// 0x0000000141582208
long sub_0000000141582208(const char* pString, char** ppEnd, int nBase)
{
    sub_00000001415821DC_Source source;
    source.p = pString;
    source.ppEnd = ppEnd;
    if (ppEnd)
        *ppEnd = (char*)pString;
    return parse_integer(0, &source, nBase, false);
}
