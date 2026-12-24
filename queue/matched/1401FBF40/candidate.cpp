#include <cstring>
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct SystemError_140B4C340 { unsigned int nCode; };
typedef unsigned long DWORD;
DWORD sub_0000000140B4D460(const char* szPath, bool bCreateParents);   // 0x0000000140B4D460
SystemError_140B4C340 sub_0000000140B4C340(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140B4C340
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
const char* sub_00000001401F8620(unsigned char nVersion, const StringView* pName);   // 0x00000001401F8620

struct File_1401FBF40
{
    void* hFile;
    ~File_1401FBF40();
};

inline unsigned long long Length_1401FBF40(const char* sz)
{
    const char* p = sz;
    while (*p)
        ++p;
    return p - sz;
}

// Opens an excel data file for writing under the version's data\global\excel folder, creating the folder first.
// 0x00000001401FBF40
File_1401FBF40 sub_00000001401FBF40(unsigned char nVersion, const char* szName)
{
    unsigned long long nLength = Length_1401FBF40(szName);
    StringView tName = { szName, nLength };
    char szFolder[0x30C];
    memset(szFolder, 0, sizeof(szFolder));
    sub_0000000140B4CA00(szFolder, sizeof(szFolder), "data\\global\\excel", sub_00000001401F8620(nVersion, &tName));
    String_1400357E0 tFolder(szFolder, szFolder[0] ? strlen(szFolder) : 0);
    sub_0000000140B4D460(tFolder.pData, true);
    char szPath[0x30C];
    sub_0000000140B4CA00(szPath, sizeof(szPath), tFolder.pData, szName);
    File_1401FBF40 tFile;
    tFile.hFile = (void*)-1;
    sub_0000000140B4C340(&tFile.hFile, szPath, 4, 0);
    if (!(tFolder.nCapacity & 0x8000000000000000ll))
    {
        char* pData = tFolder.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    return tFile;
}
