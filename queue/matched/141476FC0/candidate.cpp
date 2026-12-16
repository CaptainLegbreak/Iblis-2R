class String_141476FC0
{
public:
    String_141476FC0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141476FC0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_141476FC0
{
    StringPair_141476FC0(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_141476FC0 tFirst;
    String_141476FC0 tSecond;
};

// OID map entry: "1.3.6.1.4.1.311.20.2.3" -> "Microsoft UPN".
// 0x0000000141476FC0
StringPair_141476FC0 sub_0000000141476FC0()
{
    return StringPair_141476FC0("1.3.6.1.4.1.311.20.2.3", 22, "Microsoft UPN", 13);
}
