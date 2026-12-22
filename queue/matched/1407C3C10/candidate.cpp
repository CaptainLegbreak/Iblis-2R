// iblis: std:c++17
struct _Collvec;
extern "C" unsigned long long _Strxfrm(char* pDest, char* pDestEnd, const char* pFirst, const char* pLast, const _Collvec* pCollvec);

struct String_1407C41F0;
String_1407C41F0* sub_00000001407C41F0(String_1407C41F0* pString, unsigned long long nCount, char c);   // 0x00000001407C41F0

// The engine's std::string.
struct String_1407C3520
{
    union { char szBuf[16]; char* pPtr; };
    unsigned long long nSize;
    unsigned long long nCapacity;
    char* sub_00000001407C3520(unsigned long long nIndex);   // 0x00000001407C3520

    String_1407C3520()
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
            sub_00000001407C41F0((String_1407C41F0*)this, nNewSize - nOldSize, 0);
    }
};

// std::collate<char>
struct Collate_1407C3C10
{
    void* pVtbl;                        // 0x00
    char pad08[8];
    _Collvec* pColl;                    // 0x10 (the _Collvec is held inline)

    String_1407C3520 sub_00000001407C3C10(const char* pFirst, const char* pLast) const;
};

// collate<char>::do_transform: _Strxfrm into a string, growing it while the transform does not fit.
// 0x00000001407C3C10
String_1407C3520 Collate_1407C3C10::sub_00000001407C3C10(const char* pFirst, const char* pLast) const
{
    unsigned long long nCount;
    String_1407C3520 tString;
    for (nCount = (unsigned long long)(pLast - pFirst); 0 < nCount;)
    {
        tString.resize(nCount);
        if ((nCount = _Strxfrm(tString.sub_00000001407C3520(0), tString.sub_00000001407C3520(0) + tString.nSize, pFirst, pLast, (const _Collvec*)&pColl)) <= tString.nSize)
            break;
    }
    tString.resize(nCount);
    return tString;
}
