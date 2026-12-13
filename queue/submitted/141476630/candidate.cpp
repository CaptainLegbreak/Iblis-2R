// Botan's OID table: a pair of strings, an object identifier and its name, built from two C strings.
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

class String_141476630
{
public:
    String_141476630(const char* szText)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, strlen(szText));
    }
    String_141476630* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_141476630
{
    String_141476630 sOid;
    String_141476630 sName;
    OidName_141476630(const char* szOid, const char* szName);
};

// 0x0000000141476630
OidName_141476630::OidName_141476630(const char* szOid, const char* szName)
    : sOid(szOid), sName(szName)
{
}
