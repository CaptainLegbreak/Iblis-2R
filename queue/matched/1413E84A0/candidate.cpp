// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1413E84A0
{
public:
    String_1413E84A0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E84A0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1413E84A0
{
    String_1413E84A0 sOid;
    String_1413E84A0 sName;
    OidName_1413E84A0();
};

// 0x00000001413E84A0
OidName_1413E84A0::OidName_1413E84A0()
    : sOid("1.3.132.1.12", 0xc), sName("ECDH", 0x4)
{
}
