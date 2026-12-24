// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1413E83E0
{
public:
    String_1413E83E0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E83E0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1413E83E0
{
    String_1413E83E0 sOid;
    String_1413E83E0 sName;
    OidName_1413E83E0();
};

// 0x00000001413E83E0
OidName_1413E83E0::OidName_1413E83E0()
    : sOid("1.3.101.110", 0xb), sName("Curve25519", 0xa)
{
}
