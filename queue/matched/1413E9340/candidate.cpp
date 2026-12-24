// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1413E9340
{
public:
    String_1413E9340(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E9340* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1413E9340
{
    String_1413E9340 sOid;
    String_1413E9340 sName;
    OidName_1413E9340();
};

// 0x00000001413E9340
OidName_1413E9340::OidName_1413E9340()
    : sOid("2.5.4.44", 0x8), sName("X520.GenerationalQualifier", 0x1a)
{
}
