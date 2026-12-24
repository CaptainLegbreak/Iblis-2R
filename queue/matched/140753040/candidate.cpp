// iblis: std:c++17
struct _Collvec;
extern "C" unsigned long long _Strxfrm(char* pDest, char* pDestEnd, const char* pFirst, const char* pLast, const _Collvec* pCollvec);

struct String_140753620;
String_140753620* sub_0000000140753620(String_140753620* pString, unsigned long long nCount, char c);   // 0x0000000140753620

// The engine's std::string.
struct String_140752950
{
    union { char szBuf[16]; char* pPtr; };
    unsigned long long nSize;
    unsigned long long nCapacity;
    char* sub_0000000140752950(unsigned long long nIndex);   // 0x0000000140752950

    String_140752950()
    {
        nSize = 0;
        nCapacity = 15;
        szBuf[0] = 0;
    }
    void resize(unsigned long long nNewSize)
    {
        unsigned long long nOldSize = nSize;
        if (nNewSize <= nOldSize)
        {
            char* p = szBuf;
            if (nCapacity >= 16)
                p = pPtr;
            nSize = nNewSize;
            p[nNewSize] = 0;
        }
        else
            sub_0000000140753620((String_140753620*)this, nNewSize - nOldSize, 0);
    }
};

// std::collate<char>
struct Collate_140753040
{
    void* pVtbl;                        // 0x00
    char pad08[8];
    _Collvec* pColl;                    // 0x10 (the _Collvec is held inline)

    String_140752950 sub_0000000140753040(const char* pFirst, const char* pLast) const;
};

// collate<char>::do_transform: _Strxfrm into a string, growing it while the transform does not fit.
// 0x0000000140753040
String_140752950 Collate_140753040::sub_0000000140753040(const char* pFirst, const char* pLast) const
{
    unsigned long long nCount;
    String_140752950 tString;
    for (nCount = (unsigned long long)(pLast - pFirst); 0 < nCount;)
    {
        tString.resize(nCount);
        if ((nCount = _Strxfrm(tString.sub_0000000140752950(0), tString.sub_0000000140752950(0) + tString.nSize, pFirst, pLast, (const _Collvec*)&pColl)) <= tString.nSize)
            break;
    }
    tString.resize(nCount);
    return tString;
}
