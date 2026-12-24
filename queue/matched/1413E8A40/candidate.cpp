class String_1413E8A40
{
public:
    String_1413E8A40(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E8A40* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_1413E8A40
{
    StringPair_1413E8A40(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_1413E8A40 tFirst;
    String_1413E8A40 tSecond;
};

// OID map entry: "1.3.6.1.5.5.7.1.1" -> "PKIX.AuthorityInformationAccess".
// 0x00000001413E8A40
StringPair_1413E8A40 sub_00000001413E8A40()
{
    return StringPair_1413E8A40("1.3.6.1.5.5.7.1.1", 17, "PKIX.AuthorityInformationAccess", 31);
}
