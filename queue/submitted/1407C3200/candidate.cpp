extern "C" unsigned long long __cdecl strlen(const char* psz);
#pragma intrinsic(strlen)

void sub_0000000140BC6CC0(char* pBuffer, int nSize, const void* pArg); // 0x0000000140BC6CC0

struct StringView_1407C3200
{
    const char* pData;          // 0x00
    unsigned long long nLength; // 0x08

    StringView_1407C3200(const char* psz)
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

void sub_0000000140B1A070(const StringView_1407C3200& tPath); // 0x0000000140B1A070
struct Archive_140B297D0;
struct StringView_140B1A200;
Archive_140B297D0* sub_0000000140B1A200(const StringView_140B1A200* tPath);   // 0x0000000140B1A200

// Formats a path into a local buffer, then hands it on as an absolute path (leading slash or a drive letter
// and slash) or as a relative one.
// 0x00000001407C3200
void sub_00000001407C3200(const void* pArg)
{
    char szPath[0x30C];
    sub_0000000140BC6CC0(szPath, sizeof(szPath), pArg);
    if (szPath[0] == '/' || szPath[0] == '\\' || (szPath[0] && szPath[1] == ':' && (szPath[2] == '/' || szPath[2] == '\\')))
    {
        StringView_1407C3200 tView(szPath);
        sub_0000000140B1A200((const StringView_140B1A200*)&tView);
    }
    else
    {
        StringView_1407C3200 tView(szPath);
        sub_0000000140B1A070(tView);
    }
}
