// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_141477A40
{
public:
    String_141477A40(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141477A40* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_141477A40
{
    String_141477A40 sOid;
    String_141477A40 sName;
    OidName_141477A40();
};

// 0x0000000141477A40
OidName_141477A40::OidName_141477A40()
    : sOid("2.5.4.5", 0x7), sName("X520.SerialNumber", 0x11)
{
}
