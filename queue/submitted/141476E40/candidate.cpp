class String_141476E40
{
public:
    String_141476E40(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141476E40* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_141476E40
{
    StringPair_141476E40(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_141476E40 tFirst;
    String_141476E40 tSecond;
};

// OID map entry: "1.3.6.1.4.1.25258.1.5" -> "XMSS".
// 0x0000000141476E40
StringPair_141476E40 sub_0000000141476E40()
{
    return StringPair_141476E40("1.3.6.1.4.1.25258.1.5", 21, "XMSS", 4);
}
