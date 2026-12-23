struct View_140111C30
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};

// One file inside an act's combined_ds1.bin: where its bytes start, how many there are, and its name.
struct Ds1Entry_1402E7A50
{
    unsigned int nOffset;                   // 0x00
    unsigned int nSize;                     // 0x04
    char szName[0x28];                      // 0x08
};

struct Ds1Archive_1402E7A50
{
    unsigned int nCount;                    // 0x00
    Ds1Entry_1402E7A50 aEntries[1];         // 0x04, sorted by name
};

struct Ds1Cache_1402E7A50
{
    Ds1Archive_1402E7A50* pArchive;         // 0x00
    int nLoaded;                            // 0x08
    char unk0x0C[0x0C];
};
extern Ds1Cache_1402E7A50 g_0000000141E15598[5];   // 0x0000000141E15598
extern View_140111C30 g_00000001419F01A0[5];        // 0x00000001419F01A0

struct Span_1402E7A50
{
    const void* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Span_1402E7A50() : pData(nullptr), nSize(0) {}
    Span_1402E7A50(const void* p, unsigned long long n) : pData(p), nSize(n) {}
};

void sub_0000000140BC6CC0(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140BC6CC0

inline int StrNCmp_1402E7A50(const char* a, const char* b, unsigned long long n)
{
    while (n)
    {
        const int c1 = (unsigned char)*a++;
        --n;
        const int c2 = (unsigned char)*b++;
        if (!c1 || c1 != c2)
        {
            return c1 - c2;
        }
    }
    return 0;
}

inline int StrCmp_1402E7A50(const char* a, const char* b)
{
    int c1 = (unsigned char)*a++;
    int c2 = (unsigned char)*b++;
    while (c1 && c1 == c2)
    {
        c1 = (unsigned char)*a++;
        c2 = (unsigned char)*b++;
    }
    return c1 - c2;
}

// Finds a DS1 file in the combined_ds1.bin of its act: the bytes and their count, or nothing when the act
// is not loaded or the file is not in it.
// 0x00000001402E7A50
Span_1402E7A50* sub_00000001402E7A50(Span_1402E7A50* pResult, const char* szPath)
{
    *pResult = Span_1402E7A50();

    char szName[0x9B];
    sub_0000000140BC6CC0(szName, sizeof(szName), szPath);
    for (char* p = szName; *p; ++p)
    {
        const unsigned char c = *p;
        *p = (unsigned char)(c - 'A') <= 25 ? c + 32 : c;
    }

    unsigned char nAct = 0;
    for (; nAct < 5; ++nAct)
    {
        if (!StrNCmp_1402E7A50(szName, g_00000001419F01A0[nAct].pText, g_00000001419F01A0[nAct].nLength))
        {
            break;
        }
    }

    if (nAct < 5 && g_0000000141E15598[nAct].nLoaded)
    {
        const char* szFile = szName + g_00000001419F01A0[nAct].nLength;
        Ds1Archive_1402E7A50* pArchive = g_0000000141E15598[nAct].pArchive;
        Ds1Entry_1402E7A50* pFirst = pArchive->aEntries;
        Ds1Entry_1402E7A50* pLast = pFirst + pArchive->nCount;
        while (pFirst != pLast)
        {
            Ds1Entry_1402E7A50* pMid = pFirst + (pLast - pFirst) / 2;
            if (StrCmp_1402E7A50(pMid->szName, szFile) < 0)
            {
                pFirst = pMid + 1;
            }
            else
            {
                pLast = pMid;
            }
        }

        if (!StrCmp_1402E7A50(pFirst->szName, szFile))
        {
            *pResult = Span_1402E7A50((const char*)pArchive + pFirst->nOffset, pFirst->nSize);
        }
    }
    return pResult;
}
