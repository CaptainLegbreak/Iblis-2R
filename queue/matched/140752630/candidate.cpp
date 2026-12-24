extern "C" unsigned long long __cdecl strlen(const char* psz);
#pragma intrinsic(strlen)

void sub_0000000140B4C850(char* pBuffer, int nSize, const void* pArg); // 0x0000000140B4C850

struct StringView_140752630
{
    const char* pData;          // 0x00
    unsigned long long nLength; // 0x08

    StringView_140752630(const char* psz)
    {
        pData = psz;
        nLength = Length(psz);
    }

    static unsigned long long Length(const char* psz)
    {
        if (*psz)
            return strlen(psz);
        return 0;
    }
};

void sub_0000000140AA01D0(const StringView_140752630& tPath); // 0x0000000140AA01D0
struct Archive_140AAF7D0;
struct StringView_140AA0350;
Archive_140AAF7D0* sub_0000000140AA0350(const StringView_140AA0350* tPath);   // 0x0000000140AA0350

// Formats a path into a local buffer, then hands it on as an absolute path (leading slash or a drive letter
// and slash) or as a relative one.
// 0x0000000140752630
void sub_0000000140752630(const void* pArg)
{
    char szPath[0x30C];
    sub_0000000140B4C850(szPath, sizeof(szPath), pArg);
    if (szPath[0] == '/' || szPath[0] == '\\' || (szPath[0] && szPath[1] == ':' && (szPath[2] == '/' || szPath[2] == '\\')))
    {
        StringView_140752630 tView(szPath);
        sub_0000000140AA0350((const StringView_140AA0350*)&tView);
    }
    else
    {
        StringView_140752630 tView(szPath);
        sub_0000000140AA01D0(tView);
    }
}
