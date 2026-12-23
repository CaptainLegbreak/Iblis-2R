int sub_000000014081CA30(char* szBuffer, const char* szFormat, ...);   // 0x000000014081CA30

struct File_140D47E60
{
    char unk0x00[0x10];
    unsigned long long nSize;               // 0x10
    char unk0x18[0x08];
    const char* szName;                     // 0x20
};
struct Folder_140D47E60
{
    char unk0x000[0x360];
    File_140D47E60** ppFiles;               // 0x360
    unsigned long long nFiles;              // 0x368
};
// Looks for the saved game of the character with the given name.
struct HasCharacter_140D47E60
{
    const char* const* pszName;             // 0x00
};

inline bool IsUpper(unsigned int c) { return c >= 'A' && c <= 'Z'; }
inline int Lower(int c) { return IsUpper(c) ? c + 0x20 : c; }
// Compares two texts without regard to the case of the letters A to Z.
inline int CompareNoCase(const char* sz1, const char* sz2)
{
    int n1, n2;
    do
    {
        n1 = (unsigned char)Lower(*sz1++);
        n2 = (unsigned char)Lower(*sz2++);
    } while (n1 && n1 == n2);
    return n1 - n2;
}

// Where a file name's extension starts, or its end when it has none; a leading dot is part of the name.
inline const char* FindExtension(const char* szPath)
{
    const char* p = szPath;
    const char* pDot = nullptr;
    bool bStart = true;
    while (*p)
    {
        if (*p == '/' || *p == '\\')
        {
            pDot = nullptr;
            bStart = true;
        }
        else if (*p == '.' && !bStart)
            pDot = p;
        else
            bStart = false;
        ++p;
    }
    return pDot ? pDot : p;
}

// Says whether the folder holds the saved game (.d2s) of the character.
// 0x0000000140D47E60
bool sub_0000000140D47E60(const HasCharacter_140D47E60* pThis, const Folder_140D47E60* pFolder)
{
    for (File_140D47E60 *const *p = pFolder->ppFiles, *const *pEnd = pFolder->ppFiles + pFolder->nFiles; p != pEnd; ++p)
    {
        if ((*p)->nSize > 0)
        {
            const char* szFile = (*p)->szName;
            if (CompareNoCase(FindExtension(szFile), ".d2s") == 0)
            {
                char szCharacter[0x40] = {};
                sub_000000014081CA30(szCharacter, "%s", szFile);
                *(char*)FindExtension(szCharacter) = 0;
                if (CompareNoCase(szCharacter, *pThis->pszName) == 0)
                    return true;
            }
        }
    }
    return false;
}
