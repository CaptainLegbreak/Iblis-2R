#include <cstring>
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct SystemError_140BC66E0 { unsigned int nCode; };
typedef unsigned long DWORD;
DWORD sub_0000000140BC7800(const char* szPath, bool bCreateParents);   // 0x0000000140BC7800
SystemError_140BC66E0 sub_0000000140BC66E0(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140BC66E0
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
const char* sub_000000014023D760(unsigned char nVersion, const StringView* pName);   // 0x000000014023D760

struct File_140241290
{
    void* hFile;
    ~File_140241290();
};

inline unsigned long long Length_140241290(const char* sz)
{
    const char* p = sz;
    while (*p)
        ++p;
    return p - sz;
}

// Opens an excel data file for writing under the version's data\global\excel folder, creating the folder first.
// 0x0000000140241290
File_140241290 sub_0000000140241290(unsigned char nVersion, const char* szName)
{
    unsigned long long nLength = Length_140241290(szName);
    StringView tName = { szName, nLength };
    char szFolder[0x30C];
    memset(szFolder, 0, sizeof(szFolder));
    sub_0000000140BC6E70(szFolder, sizeof(szFolder), "data\\global\\excel", sub_000000014023D760(nVersion, &tName));
    String_140035890 tFolder(szFolder, szFolder[0] ? strlen(szFolder) : 0);
    sub_0000000140BC7800(tFolder.pData, true);
    char szPath[0x30C];
    sub_0000000140BC6E70(szPath, sizeof(szPath), tFolder.pData, szName);
    File_140241290 tFile;
    tFile.hFile = (void*)-1;
    sub_0000000140BC66E0(&tFile.hFile, szPath, 4, 0);
    if (!(tFolder.nCapacity & 0x8000000000000000ll))
    {
        char* pData = tFolder.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    return tFile;
}
