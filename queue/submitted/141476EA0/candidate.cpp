class String_141476EA0
{
public:
    String_141476EA0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141476EA0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_141476EA0
{
    StringPair_141476EA0(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_141476EA0 tFirst;
    String_141476EA0 tSecond;
};

// OID map entry: "1.3.6.1.4.1.25258.1.6.1" -> "GOST-34.10/EMSA1(SHA-256)".
// 0x0000000141476EA0
StringPair_141476EA0 sub_0000000141476EA0()
{
    return StringPair_141476EA0("1.3.6.1.4.1.25258.1.6.1", 23, "GOST-34.10/EMSA1(SHA-256)", 25);
}
