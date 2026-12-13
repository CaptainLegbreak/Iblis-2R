// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_141476AE0
{
public:
    String_141476AE0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141476AE0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_141476AE0
{
    String_141476AE0 sOid;
    String_141476AE0 sName;
    OidName_141476AE0();
};

// 0x0000000141476AE0
OidName_141476AE0::OidName_141476AE0()
    : sOid("1.3.132.1.12", 0xc), sName("ECDH", 0x4)
{
}
