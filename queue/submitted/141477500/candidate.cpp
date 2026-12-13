class String_141477500
{
public:
    String_141477500(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141477500* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_141477500
{
    StringPair_141477500(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_141477500 tFirst;
    String_141477500 tSecond;
};

// OID map entry: "2.5.29.20" -> "X509v3.CRLNumber".
// 0x0000000141477500
StringPair_141477500 sub_0000000141477500()
{
    return StringPair_141477500("2.5.29.20", 9, "X509v3.CRLNumber", 16);
}
