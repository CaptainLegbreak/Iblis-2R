struct _Ctypevec;
unsigned short _Towupper(unsigned short nChar, const _Ctypevec* pCtype);

struct ctype_wchar_1414D8984
{
    void* pVtable;
    void* pRefs;
    unsigned char aCtype[1];

    const unsigned short* do_toupper(unsigned short* pFirst, const unsigned short* pLast) const;
};

// 0x00000001414D8984
const unsigned short* ctype_wchar_1414D8984::do_toupper(unsigned short* pFirst, const unsigned short* pLast) const
{
    for (; pFirst != pLast; ++pFirst)
        *pFirst = _Towupper(*pFirst, (const _Ctypevec*)aCtype);
    return pFirst;
}
