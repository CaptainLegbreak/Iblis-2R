struct _Ctypevec;
unsigned short _Towupper(unsigned short nChar, const _Ctypevec* pCtype);

struct ctype_wchar_141566FC4
{
    void* pVtable;
    void* pRefs;
    unsigned char aCtype[1];

    const unsigned short* do_toupper(unsigned short* pFirst, const unsigned short* pLast) const;
};

// 0x0000000141566FC4
const unsigned short* ctype_wchar_141566FC4::do_toupper(unsigned short* pFirst, const unsigned short* pLast) const
{
    for (; pFirst != pLast; ++pFirst)
        *pFirst = _Towupper(*pFirst, (const _Ctypevec*)aCtype);
    return pFirst;
}
