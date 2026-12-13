class String_1414774A0
{
public:
    String_1414774A0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1414774A0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_1414774A0
{
    StringPair_1414774A0(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_1414774A0 tFirst;
    String_1414774A0 tSecond;
};

// OID map entry: "2.5.29.15" -> "X509v3.KeyUsage".
// 0x00000001414774A0
StringPair_1414774A0 sub_00000001414774A0()
{
    return StringPair_1414774A0("2.5.29.15", 9, "X509v3.KeyUsage", 15);
}
