// Lowercases a wide character range in place with the facet's locale data.
struct Ctypevec_1414D892C
{
    unsigned int nPage;
    const short* pTable;
    int nDelfl;
    const wchar_t* szLocaleName;
};

extern "C" wchar_t __cdecl _Towlower(wchar_t ch, const Ctypevec_1414D892C* pCtype);

class CtypeWide_1414D892C
{
public:
    virtual ~CtypeWide_1414D892C();
    const wchar_t* LowerRange(wchar_t* pFirst, const wchar_t* pLast) const;

    void* pRefs;
    Ctypevec_1414D892C tCtype;
};

// 0x00000001414D892C
const wchar_t* CtypeWide_1414D892C::LowerRange(wchar_t* pFirst, const wchar_t* pLast) const
{
    for (; pFirst != pLast; ++pFirst)
        *pFirst = _Towlower(*pFirst, &tCtype);
    return pFirst;
}
