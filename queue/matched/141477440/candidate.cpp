class String_141477440
{
public:
    String_141477440(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141477440* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_141477440
{
    StringPair_141477440(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_141477440 tFirst;
    String_141477440 tSecond;
};

// OID map entry: "2.5.29.14" -> "X509v3.SubjectKeyIdentifier".
// 0x0000000141477440
StringPair_141477440 sub_0000000141477440()
{
    return StringPair_141477440("2.5.29.14", 9, "X509v3.SubjectKeyIdentifier", 27);
}
