// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1413E8500
{
public:
    String_1413E8500(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E8500* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1413E8500
{
    String_1413E8500 sOid;
    String_1413E8500 sName;
    OidName_1413E8500();
};

// 0x00000001413E8500
OidName_1413E8500::OidName_1413E8500()
    : sOid("1.3.14.3.2.26", 0xd), sName("SHA-160", 0x7)
{
}
