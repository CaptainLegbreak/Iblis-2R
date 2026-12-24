// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1413E8320
{
public:
    String_1413E8320(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E8320* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1413E8320
{
    String_1413E8320 sOid;
    String_1413E8320 sName;
    OidName_1413E8320();
};

// 0x00000001413E8320
OidName_1413E8320::OidName_1413E8320()
    : sOid("1.2.840.113549.2.13", 0x13), sName("HMAC(SHA-512-256)", 0x11)
{
}
