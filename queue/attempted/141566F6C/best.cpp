// Lowercases a wide character range in place with the facet's locale data.
struct Ctypevec_141566F6C
{
    unsigned int nPage;
    const short* pTable;
    int nDelfl;
    const wchar_t* szLocaleName;
};

extern "C" wchar_t __cdecl _Towlower(wchar_t ch, const Ctypevec_141566F6C* pCtype);

class CtypeWide_141566F6C
{
public:
    virtual ~CtypeWide_141566F6C();
    const wchar_t* LowerRange(wchar_t* pFirst, const wchar_t* pLast) const;

    void* pRefs;
    Ctypevec_141566F6C tCtype;
};

// 0x0000000141566F6C
const wchar_t* CtypeWide_141566F6C::LowerRange(wchar_t* pFirst, const wchar_t* pLast) const
{
    for (; pFirst != pLast; ++pFirst)
        *pFirst = _Towlower(*pFirst, &tCtype);
    return pFirst;
}
