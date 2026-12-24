struct sub_00000001414F3A64_Source { const char* p; char** ppEnd; };
long parse_integer(void* pPtd, sub_00000001414F3A64_Source* pSource, int nBase, bool bSigned);   // 0x00000001414E78EC

// 0x00000001414F3A90
long sub_00000001414F3A90(const char* pString, char** ppEnd, int nBase)
{
    sub_00000001414F3A64_Source source;
    source.p = pString;
    source.ppEnd = ppEnd;
    if (ppEnd)
        *ppEnd = (char*)pString;
    return parse_integer(0, &source, nBase, false);
}
