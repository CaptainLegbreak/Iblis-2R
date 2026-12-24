struct Ctypevec_140751A50;
extern "C" int _Tolower(int nChar, const Ctypevec_140751A50* pCtype);

struct Ctype_140751A50
{
    char pad_0000[0x10];        // 0x00
    char aCtype[0x20];          // 0x10
};

// 0x0000000140751A50
const char* sub_0000000140751A50(const Ctype_140751A50* pCtype, char* pFirst, const char* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        *pFirst = (char)_Tolower((unsigned char)*pFirst, (const Ctypevec_140751A50*)pCtype->aCtype);
    return pFirst;
}
