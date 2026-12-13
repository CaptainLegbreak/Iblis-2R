// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_141476B40
{
public:
    String_141476B40(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141476B40* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_141476B40
{
    String_141476B40 sOid;
    String_141476B40 sName;
    OidName_141476B40();
};

// 0x0000000141476B40
OidName_141476B40::OidName_141476B40()
    : sOid("1.3.14.3.2.26", 0xd), sName("SHA-160", 0x7)
{
}
