// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_141477AA0
{
public:
    String_141477AA0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141477AA0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_141477AA0
{
    String_141477AA0 sOid;
    String_141477AA0 sName;
    OidName_141477AA0();
};

// 0x0000000141477AA0
OidName_141477AA0::OidName_141477AA0()
    : sOid("2.5.4.7", 0x7), sName("X520.Locality", 0xd)
{
}
