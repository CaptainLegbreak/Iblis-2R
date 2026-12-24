// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1413E82C0
{
public:
    String_1413E82C0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E82C0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1413E82C0
{
    String_1413E82C0 sOid;
    String_1413E82C0 sName;
    OidName_1413E82C0();
};

// 0x00000001413E82C0
OidName_1413E82C0::OidName_1413E82C0()
    : sOid("1.2.840.113549.1.9.4", 0x14), sName("PKCS9.MessageDigest", 0x13)
{
}
