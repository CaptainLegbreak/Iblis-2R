class String_1413E89E0
{
public:
    String_1413E89E0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E89E0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_1413E89E0
{
    StringPair_1413E89E0(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_1413E89E0 tFirst;
    String_1413E89E0 tSecond;
};

// OID map entry: "1.3.6.1.4.1.8301.3.1.2.9.0.38" -> "secp521r1".
// 0x00000001413E89E0
StringPair_1413E89E0 sub_00000001413E89E0()
{
    return StringPair_1413E89E0("1.3.6.1.4.1.8301.3.1.2.9.0.38", 29, "secp521r1", 9);
}
