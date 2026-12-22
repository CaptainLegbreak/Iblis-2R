extern "C" __declspec(dllimport) int __stdcall CreateDirectoryW(const wchar_t* szPath, void* pSecurity);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesW(const wchar_t* szPath);
wchar_t* sub_0000000141571158(const wchar_t* pString, wchar_t nCharacter);   // 0x0000000141571158

// Makes a directory and any missing parents (either slash separates); true when the directory exists afterwards.
// 0x0000000140BED0A0
bool sub_0000000140BED0A0(wchar_t* szPath)
{
    if (CreateDirectoryW(szPath, nullptr))
        return true;

    unsigned long nAttributes = GetFileAttributesW(szPath);
    if (nAttributes != 0xFFFFFFFF)
        return (nAttributes & 0x10) != 0;

    wchar_t* pSlash = sub_0000000141571158(szPath, L'\\');
    wchar_t* pOther = sub_0000000141571158(szPath, L'/');
    if (pSlash < pOther)
        pSlash = pOther;
    if (!pSlash)
        return false;

    *pSlash = 0;
    if (!sub_0000000140BED0A0(szPath))
        return false;
    *pSlash = L'\\';
    return CreateDirectoryW(szPath, nullptr) != 0;
}
