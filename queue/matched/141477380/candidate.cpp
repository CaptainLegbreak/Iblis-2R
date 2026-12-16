class String_141477380
{
public:
    String_141477380(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141477380* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_141477380
{
    StringPair_141477380(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_141477380 tFirst;
    String_141477380 tSecond;
};

// OID map entry: "2.16.840.1.101.3.4.3.9" -> "ECDSA/EMSA1(SHA-3(224))".
// 0x0000000141477380
StringPair_141477380 sub_0000000141477380()
{
    return StringPair_141477380("2.16.840.1.101.3.4.3.9", 22, "ECDSA/EMSA1(SHA-3(224))", 23);
}
