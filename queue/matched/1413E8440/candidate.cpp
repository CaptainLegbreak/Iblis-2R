// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1413E8440
{
public:
    String_1413E8440(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E8440* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1413E8440
{
    String_1413E8440 sOid;
    String_1413E8440 sName;
    OidName_1413E8440();
};

// 0x00000001413E8440
OidName_1413E8440::OidName_1413E8440()
    : sOid("1.3.101.112", 0xb), sName("Ed25519", 0x7)
{
}
