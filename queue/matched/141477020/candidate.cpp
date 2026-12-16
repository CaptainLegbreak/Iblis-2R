class String_141477020
{
public:
    String_141477020(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141477020* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_141477020
{
    StringPair_141477020(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_141477020 tFirst;
    String_141477020 tSecond;
};

// OID map entry: "1.3.6.1.4.1.8301.3.1.2.9.0.38" -> "secp521r1".
// 0x0000000141477020
StringPair_141477020 sub_0000000141477020()
{
    return StringPair_141477020("1.3.6.1.4.1.8301.3.1.2.9.0.38", 29, "secp521r1", 9);
}
