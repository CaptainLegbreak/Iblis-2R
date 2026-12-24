class String_1413E8F20
{
public:
    String_1413E8F20(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E8F20* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_1413E8F20
{
    StringPair_1413E8F20(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_1413E8F20 tFirst;
    String_1413E8F20 tSecond;
};

// OID map entry: "2.5.29.21" -> "X509v3.ReasonCode".
// 0x00000001413E8F20
StringPair_1413E8F20 sub_00000001413E8F20()
{
    return StringPair_1413E8F20("2.5.29.21", 9, "X509v3.ReasonCode", 17);
}
