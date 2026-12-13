// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1414778C0
{
public:
    String_1414778C0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1414778C0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1414778C0
{
    String_1414778C0 sOid;
    String_1414778C0 sName;
    OidName_1414778C0();
};

// 0x00000001414778C0
OidName_1414778C0::OidName_1414778C0()
    : sOid("2.5.4.3", 0x7), sName("X520.CommonName", 0xf)
{
}
