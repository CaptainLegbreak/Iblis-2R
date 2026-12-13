// A pair of strings, an object identifier and its name, built from literals with their known lengths.
class String_1414769C0
{
public:
    String_1414769C0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1414769C0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1414769C0
{
    String_1414769C0 sOid;
    String_1414769C0 sName;
    OidName_1414769C0();
};

// 0x00000001414769C0
OidName_1414769C0::OidName_1414769C0()
    : sOid("1.2.840.113549.2.5", 0x12), sName("MD5", 0x3)
{
}
