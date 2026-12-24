struct Ctypevec_140751AB0;
extern "C" int _Toupper(int nChar, const Ctypevec_140751AB0* pCtype);

struct Ctype_140751AB0
{
    char pad_0000[0x10];        // 0x00
    char aCtype[0x20];          // 0x10
};

// 0x0000000140751AB0
const char* sub_0000000140751AB0(const Ctype_140751AB0* pCtype, char* pFirst, const char* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        *pFirst = (char)_Toupper((unsigned char)*pFirst, (const Ctypevec_140751AB0*)pCtype->aCtype);
    return pFirst;
}
