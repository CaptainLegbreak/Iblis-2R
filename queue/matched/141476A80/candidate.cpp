// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_141476A80
{
public:
    String_141476A80(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141476A80* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_141476A80
{
    String_141476A80 sOid;
    String_141476A80 sName;
    OidName_141476A80();
};

// 0x0000000141476A80
OidName_141476A80::OidName_141476A80()
    : sOid("1.3.101.112", 0xb), sName("Ed25519", 0x7)
{
}
