class String_141477080
{
public:
    String_141477080(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141477080* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_141477080
{
    StringPair_141477080(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_141477080 tFirst;
    String_141477080 tSecond;
};

// OID map entry: "1.3.6.1.5.5.7.1.1" -> "PKIX.AuthorityInformationAccess".
// 0x0000000141477080
StringPair_141477080 sub_0000000141477080()
{
    return StringPair_141477080("1.3.6.1.5.5.7.1.1", 17, "PKIX.AuthorityInformationAccess", 31);
}
