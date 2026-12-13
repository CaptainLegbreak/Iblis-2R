// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_141476960
{
public:
    String_141476960(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141476960* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_141476960
{
    String_141476960 sOid;
    String_141476960 sName;
    OidName_141476960();
};

// 0x0000000141476960
OidName_141476960::OidName_141476960()
    : sOid("1.2.840.113549.2.13", 0x13), sName("HMAC(SHA-512-256)", 0x11)
{
}
