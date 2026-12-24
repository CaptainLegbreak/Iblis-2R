// Botan's OID table: a pair of strings, an object identifier and its name, built from two C strings.
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

class String_1413E7FF0
{
public:
    String_1413E7FF0(const char* szText)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, strlen(szText));
    }
    String_1413E7FF0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct OidName_1413E7FF0
{
    String_1413E7FF0 sOid;
    String_1413E7FF0 sName;
    OidName_1413E7FF0(const char* szOid, const char* szName);
};

// 0x00000001413E7FF0
OidName_1413E7FF0::OidName_1413E7FF0(const char* szOid, const char* szName)
    : sOid(szOid), sName(szName)
{
}
