class String_1413E9520
{
public:
    String_1413E9520(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E9520* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_1413E9520
{
    StringPair_1413E9520(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_1413E9520 tFirst;
    String_1413E9520 tSecond;
};

// OID map entry: "2.5.8.1.1" -> "RSA".
// 0x00000001413E9520
StringPair_1413E9520 sub_00000001413E9520()
{
    return StringPair_1413E9520("2.5.8.1.1", 9, "RSA", 3);
}
