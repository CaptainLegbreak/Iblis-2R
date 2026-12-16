class String_141477B60
{
public:
    String_141477B60(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141477B60* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_141477B60
{
    StringPair_141477B60(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_141477B60 tFirst;
    String_141477B60 tSecond;
};

// OID map entry: "2.5.8.1.1" -> "RSA".
// 0x0000000141477B60
StringPair_141477B60 sub_0000000141477B60()
{
    return StringPair_141477B60("2.5.8.1.1", 9, "RSA", 3);
}
