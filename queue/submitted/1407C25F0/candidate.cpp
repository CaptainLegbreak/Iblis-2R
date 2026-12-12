struct Ctypevec_1407C25F0;
extern "C" int _Toupper(int nChar, const Ctypevec_1407C25F0* pCtype);

struct Ctype_1407C25F0
{
    char pad_0000[0x10];        // 0x00
    char aCtype[0x20];          // 0x10
};

// 0x00000001407C25F0
const char* sub_00000001407C25F0(const Ctype_1407C25F0* pCtype, char* pFirst, const char* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        *pFirst = (char)_Toupper((unsigned char)*pFirst, (const Ctypevec_1407C25F0*)pCtype->aCtype);
    return pFirst;
}
