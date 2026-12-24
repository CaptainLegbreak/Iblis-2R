struct sub_00000001414F3ABC_Source { const char* p; char** ppEnd; };
long parse_integer(void* pPtd, sub_00000001414F3ABC_Source* pSource, int nBase, bool bSigned);   // 0x00000001414E6F40

// 0x00000001414F3AE8
long sub_00000001414F3AE8(const char* pString, char** ppEnd, int nBase)
{
    sub_00000001414F3ABC_Source source;
    source.p = pString;
    source.ppEnd = ppEnd;
    if (ppEnd)
        *ppEnd = (char*)pString;
    return parse_integer(0, &source, nBase, false);
}
