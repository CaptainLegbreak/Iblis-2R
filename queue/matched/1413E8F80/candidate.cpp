class String_1413E8F80
{
public:
    String_1413E8F80(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E8F80* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_1413E8F80
{
    StringPair_1413E8F80(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_1413E8F80 tFirst;
    String_1413E8F80 tSecond;
};

// OID map entry: "2.5.29.24" -> "X509v3.InvalidityDate".
// 0x00000001413E8F80
StringPair_1413E8F80 sub_00000001413E8F80()
{
    return StringPair_1413E8F80("2.5.29.24", 9, "X509v3.InvalidityDate", 21);
}
