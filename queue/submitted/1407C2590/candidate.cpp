struct Ctypevec_1407C2590;
extern "C" int _Tolower(int nChar, const Ctypevec_1407C2590* pCtype);

struct Ctype_1407C2590
{
    char pad_0000[0x10];        // 0x00
    char aCtype[0x20];          // 0x10
};

// 0x00000001407C2590
const char* sub_00000001407C2590(const Ctype_1407C2590* pCtype, char* pFirst, const char* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        *pFirst = (char)_Tolower((unsigned char)*pFirst, (const Ctypevec_1407C2590*)pCtype->aCtype);
    return pFirst;
}
