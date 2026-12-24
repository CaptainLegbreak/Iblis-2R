// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1413E9280
{
public:
    String_1413E9280(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E9280* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1413E9280
{
    String_1413E9280 sOid;
    String_1413E9280 sName;
    OidName_1413E9280();
};

// 0x00000001413E9280
OidName_1413E9280::OidName_1413E9280()
    : sOid("2.5.4.3", 0x7), sName("X520.CommonName", 0xf)
{
}
