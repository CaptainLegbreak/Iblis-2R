// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_141476900
{
public:
    String_141476900(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141476900* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_141476900
{
    String_141476900 sOid;
    String_141476900 sName;
    OidName_141476900();
};

// 0x0000000141476900
OidName_141476900::OidName_141476900()
    : sOid("1.2.840.113549.1.9.4", 0x14), sName("PKCS9.MessageDigest", 0x13)
{
}
