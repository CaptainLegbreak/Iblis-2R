// iblis: std:c++17
#include <string.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B65F70
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B65F70(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B65F70(char* szMessage, unsigned long long nSize, const SystemError_140B65F70& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B65F70(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B65F70(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B65F70(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B65F70(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

struct Bucket_140B65F70
{
    char pad_0000[0x40];
    void* p0040;                        // 0x40
    char pad_0048[0x30];
};

struct Table_140B65F70
{
    unsigned int nVersion;              // 0x00
    char pad_0004[4];
    void* hFile;                        // 0x08
};

struct Tables_140B65F70
{
    char pad_0000[0x18];
    Table_140B65F70 tTables[16];        // 0x18
};

struct String_140BCF100
{
    unsigned char nFlags;               // 0x00, bit 0: the text is in the object
    char pad_0001[7];
    union
    {
        const char* pText;              // 0x08
        char aText[8];
    };

    const char* Text() const { return nFlags & 1 ? aText : pText; }
    void Assign(const char* szText, unsigned int nLength);   // 0x0000000140BCF100
};

struct MappedRegion_140B65F70;
void sub_0000000140BD0460(void* pRegion);   // 0x0000000140BD0460
// iblis: differs this unit's own types for the same values

struct MappedRegion_140B65F70
{
    alignas(8) void* pView;             // 0x00, the explicit alignment keeps the zeroing stores unaligned
    unsigned long long nSize;           // 0x08
    unsigned long long nOffset;         // 0x10
    void* hMapping;                     // 0x18
    void* hFile;                        // 0x20

    MappedRegion_140B65F70()
    {
        pView = nullptr;
        nSize = 0;
        nOffset = 0;
        hMapping = nullptr;
        hFile = (void*)-1;
    }
    ~MappedRegion_140B65F70() { sub_0000000140BD0460(this); }
};

// The shared part of the index: how the tables are numbered now.
struct IndexControl_140B65F70
{
    char pad_0000[0x110];
    unsigned int aVersions[16];         // 0x110
};

struct SharedMemory_140B65F70
{
    IndexControl_140B65F70* pControl;   // 0x00
    unsigned long long n0008;           // 0x08
    void* p0010;                        // 0x10
    unsigned int nGeneration;           // 0x18
    bool b001C;                         // 0x1C
    MappedRegion_140B65F70 tRegion;     // 0x20

    SharedMemory_140B65F70() : pControl(nullptr), n0008(0), p0010(nullptr), nGeneration(0xFFFFFFFF), b001C(false) {}
};

struct IndexStorage_140B65F70
{
    char pad_0000[0x10];
    bool bOpen;                         // 0x10
    char pad_0011[7];
    String_140BCF100 tFolder;           // 0x18
    char pad_0028[0x10];
    int nMode;                          // 0x38
    char pad_003C[4];
    void* p0040;                        // 0x40
    void (*pf0048)();                   // 0x48
    void* p0050;                        // 0x50
    char pad_0058[0x58];
    Tables_140B65F70 tTables;           // 0xB0
    Bucket_140B65F70 tBuckets[16];      // 0x1C8
};
unsigned long sub_0000000140BC75D0(char* szPath);   // 0x0000000140BC75D0
void sub_0000000140BC6CC0(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140BC6CC0
// iblis: differs this unit's own types for the same values
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
int sub_0000000140B723C0(Tables_140B65F70* pTables, const char* szFolder, int nMode, SharedMemory_140B65F70* pShared);   // 0x0000000140B723C0
unsigned int sub_0000000140B6DA80(Bucket_140B65F70* pBucket, void** phFile, int nMode, unsigned int nTable, void* p4);   // 0x0000000140B6DA80
int sub_0000000140B67550(IndexStorage_140B65F70* pThis, void* p1, void* p2);   // 0x0000000140B67550
void sub_0000000140B5C8C0();   // 0x0000000140B5C8C0

inline bool IsSlash_140B65F70(char c)
{
    return c == '/' || c == '\\';
}

inline bool IsAbsolute_140B65F70(const char* szPath)
{
    return IsSlash_140B65F70(szPath[0]) || (szPath[0] && szPath[1] == ':' && IsSlash_140B65F70(szPath[2]));
}

// Opens the index read-only, with a control block of its own in place of the shared one.
inline int OpenReadOnly_140B65F70(IndexStorage_140B65F70* pThis)
{
    IndexControl_140B65F70 tControl = {};
    SharedMemory_140B65F70 tShared;
    tShared.pControl = &tControl;
    Tables_140B65F70* pTables = &pThis->tTables;
    int nResult = sub_0000000140B723C0(pTables, pThis->tFolder.Text(), 2, &tShared);
    if (nResult != 0)
        return nResult;
    for (unsigned int i = 0; i < 16; ++i)
    {
        nResult = sub_0000000140B6DA80(&pThis->tBuckets[i], &pThis->tTables.tTables[i].hFile, pThis->nMode, i, nullptr);
        if (nResult != 0)
        {
            sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to bind read-only mapping table `%u`", i);
            return nResult;
        }
    }
    pThis->p0040 = pThis->tBuckets[0].p0040;
    return 0;
}

// Opens the index of a folder; the result is the library's error code.
// 0x0000000140B65F70
int sub_0000000140B65F70(IndexStorage_140B65F70* pThis, const char* szFolder, int nMode, void* p3, void* pUnused, void* p4, void* p5, void* p6)
{
    char szPath[0x30C];
    if (IsAbsolute_140B65F70(szFolder))
        sub_0000000140BC6CC0(szPath, sizeof(szPath), szFolder);
    else
    {
        char szCurrent[0x30C];
        const SystemError_140B65F70 tError = { sub_0000000140BC75D0(szCurrent) };
        if (tError.nCode != 0)
        {
            char szMessage[0x100];
            ErrorText_140B65F70(szMessage, sizeof(szMessage), tError);
            sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to get current directory. Error (%u): %s", tError.nCode, szMessage);
            return 8;
        }
        sub_0000000140BC6E70(szPath, sizeof(szPath), szCurrent, szFolder);
    }
    pThis->tFolder.Assign(szPath, (unsigned int)strlen(szPath));
    pThis->nMode = nMode;
    pThis->pf0048 = sub_0000000140B5C8C0;
    pThis->p0050 = p4;
    pThis->p0040 = p3;
    const int nResult = nMode == 2 ? OpenReadOnly_140B65F70(pThis) : sub_0000000140B67550(pThis, p5, p6);
    if (nResult == 0)
        pThis->bOpen = true;
    return nResult;
}
