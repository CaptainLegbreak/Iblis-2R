class String_141477560
{
public:
    String_141477560(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141477560* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_141477560
{
    StringPair_141477560(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_141477560 tFirst;
    String_141477560 tSecond;
};

// OID map entry: "2.5.29.21" -> "X509v3.ReasonCode".
// 0x0000000141477560
StringPair_141477560 sub_0000000141477560()
{
    return StringPair_141477560("2.5.29.21", 9, "X509v3.ReasonCode", 17);
}
