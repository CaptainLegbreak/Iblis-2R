class String_141476F60
{
public:
    String_141476F60(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141476F60* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_141476F60
{
    StringPair_141476F60(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_141476F60 tFirst;
    String_141476F60 tSecond;
};

// OID map entry: "1.3.6.1.4.1.311.20.2.2" -> "Microsoft SmartcardLogon".
// 0x0000000141476F60
StringPair_141476F60 sub_0000000141476F60()
{
    return StringPair_141476F60("1.3.6.1.4.1.311.20.2.2", 22, "Microsoft SmartcardLogon", 24);
}
