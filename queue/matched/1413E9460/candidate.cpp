// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1413E9460
{
public:
    String_1413E9460(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E9460* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1413E9460
{
    String_1413E9460 sOid;
    String_1413E9460 sName;
    OidName_1413E9460();
};

// 0x00000001413E9460
OidName_1413E9460::OidName_1413E9460()
    : sOid("2.5.4.7", 0x7), sName("X520.Locality", 0xd)
{
}
