struct sub_00000001414F3B14_Source { const char* p; char** ppEnd; };
long parse_integer(void* pPtd, sub_00000001414F3B14_Source* pSource, int nBase, bool bSigned);   // 0x00000001414E7244

// 0x00000001414F3B40
long sub_00000001414F3B40(const char* pString, char** ppEnd, int nBase)
{
    sub_00000001414F3B14_Source source;
    source.p = pString;
    source.ppEnd = ppEnd;
    if (ppEnd)
        *ppEnd = (char*)pString;
    return parse_integer(0, &source, nBase, false);
}
