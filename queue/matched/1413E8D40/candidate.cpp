class String_1413E8D40
{
public:
    String_1413E8D40(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E8D40* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_1413E8D40
{
    StringPair_1413E8D40(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_1413E8D40 tFirst;
    String_1413E8D40 tSecond;
};

// OID map entry: "2.16.840.1.101.3.4.3.9" -> "ECDSA/EMSA1(SHA-3(224))".
// 0x00000001413E8D40
StringPair_1413E8D40 sub_00000001413E8D40()
{
    return StringPair_1413E8D40("2.16.840.1.101.3.4.3.9", 22, "ECDSA/EMSA1(SHA-3(224))", 23);
}
