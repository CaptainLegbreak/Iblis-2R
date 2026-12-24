class String_1413E8E00
{
public:
    String_1413E8E00(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E8E00* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_1413E8E00
{
    StringPair_1413E8E00(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_1413E8E00 tFirst;
    String_1413E8E00 tSecond;
};

// OID map entry: "2.5.29.14" -> "X509v3.SubjectKeyIdentifier".
// 0x00000001413E8E00
StringPair_1413E8E00 sub_00000001413E8E00()
{
    return StringPair_1413E8E00("2.5.29.14", 9, "X509v3.SubjectKeyIdentifier", 27);
}
