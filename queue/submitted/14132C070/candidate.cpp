typedef struct _Mbstatet
{
    unsigned long _Wchar;
    unsigned short _Byte;
    unsigned short _State;
} mbstate_t;

struct _Cvtvec
{
    unsigned int _Page;
    unsigned int _Mbcurmax;
    int _Isclocale;
    unsigned char _Isleadbyte[32];
};

extern "C" int __cdecl _Mbrtowc(wchar_t* pDst, const char* pSrc, unsigned long long nCount, mbstate_t* pState, const _Cvtvec* pCvt);

// The wchar_t/char codecvt facet (only the conversion data the function uses).
struct Codecvt_14132C070
{
    void* pVtbl;                            // 0x00
    void* pUnknown08;                       // 0x08
    _Cvtvec tCvt;                           // 0x10

    int do_length(mbstate_t& tState, const char* pFirst, const char* pLast, unsigned long long nCount) const;
};

// codecvt<wchar_t, char, mbstate_t>::do_length: how many bytes of [pFirst, pLast) make up at most nCount
// wide characters.
// 0x000000014132C070
int Codecvt_14132C070::do_length(mbstate_t& tState, const char* pFirst, const char* pLast, unsigned long long nCount) const
{
    const char* pStart = pFirst;
    for (; nCount; --nCount)
    {
        if (pFirst == pLast)
            break;
        wchar_t ch;
        int nBytes = _Mbrtowc(&ch, pFirst, (unsigned long long)(pLast - pFirst), &tState, &tCvt);
        if (nBytes < 0)
            break;
        if (nBytes == 0)
            nBytes = 1;
        pFirst += nBytes;
    }
    long long nLength = pFirst - pStart;
    const long long nMax = 0x7fffffff;
    return (int)(nMax < nLength ? nMax : nLength);
}
