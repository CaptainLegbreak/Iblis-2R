// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1413E8380
{
public:
    String_1413E8380(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E8380* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1413E8380
{
    String_1413E8380 sOid;
    String_1413E8380 sName;
    OidName_1413E8380();
};

// 0x00000001413E8380
OidName_1413E8380::OidName_1413E8380()
    : sOid("1.2.840.113549.2.5", 0x12), sName("MD5", 0x3)
{
}
