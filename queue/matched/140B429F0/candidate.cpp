#include <string.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B429F0
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B429F0(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B429F0(char* szMessage, unsigned long long nSize, const SystemError_140B429F0& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B429F0(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B429F0(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B429F0(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B429F0(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

struct IAllocator_140B305F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Element_140B305F0
{
    unsigned long long a[2];
};

struct Container_140B30360;
void sub_0000000140B302D0(Container_140B30360* pItems, unsigned long long nCount);   // 0x0000000140B302D0
// iblis: differs this unit's own types for the same values

// A growable array of 16-byte elements through the allocator adapter.
struct Array_140B305F0
{
    IAllocator_140B305F0* pAllocator;       // 0x00
    Element_140B305F0* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    ~Array_140B305F0() { pAllocator->Free(pData); }
    __forceinline Array_140B305F0& operator=(Array_140B305F0&& tOther)
    {
        if (pAllocator == tOther.pAllocator)
        {
            pAllocator->Free(pData);
            pData = tOther.pData;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.pData = nullptr;
            tOther.nSize = 0;
            tOther.nCapacity = 0;
        }
        else
        {
            sub_0000000140B302D0(reinterpret_cast<Container_140B30360*>(this), tOther.nSize);
            Element_140B305F0* pNew = pData;
            unsigned long long nCount = tOther.nSize;
            if (nCount)
                memcpy(pNew, tOther.pData, nCount * sizeof(Element_140B305F0));
            pData = pNew;
            nSize = tOther.nSize;
        }
        return *this;
    }
};

struct Range_140B429F0
{
    void* pFirst;
    void* pLast;
    void* pEnd;
};

// What a CDN config file holds.
struct Tables_140B31EE0
{
    Array_140B305F0 tArchives;              // 0x00
    Array_140B305F0 tArchiveSizes;          // 0x18
    Array_140B305F0 tPatchArchives;         // 0x30
    Array_140B305F0 tPatchArchiveSizes;     // 0x48
    Range_140B429F0 tList60;                // 0x60
    Range_140B429F0 tList78;                // 0x78
    Range_140B429F0 tList90;                // 0x90
    Range_140B429F0 tListA8;                // 0xA8

    Tables_140B31EE0();   // 0x0000000140B31EE0
};

// A text that is kept in the object when it is short.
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
    void Assign(const char* szText, unsigned long long nLength);   // 0x0000000140BCF100
};

struct Store_140B429F0
{
    void* p0000;
    void* pTact;                        // 0x08
    String_140BCF100 tFolder;           // 0x10
    char pad_0020[0x10];
    String_140BCF100 tIndexFolder;      // 0x30
    char pad_0040[0x10];
    unsigned char aConfigKey[0x10];     // 0x50
    char pad_0060[0x70];
    Array_140B305F0 tArchives;          // 0xD0
    char pad_00E8[0x70];
    Array_140B305F0 tPatchArchives;     // 0x158
};

unsigned char sub_0000000140B41D60(Tables_140B31EE0* pTables, void* pTact, const char* szFolder, const unsigned char* pKey);   // 0x0000000140B41D60
unsigned char sub_0000000140B43060(Store_140B429F0* pThis, Tables_140B31EE0* pTables);   // 0x0000000140B43060
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
SystemError_140B429F0 sub_0000000140BC7800(const char* szPath, bool bCreateParents);   // 0x0000000140BC7800
// iblis: differs this unit's own types for the same values
extern const char* g_0000000141D1C640[];   // 0x0000000141D1C640
extern const char g_00000001416A72B8[];   // 0x00000001416A72B8

// The length of a folder with its last separator.
inline unsigned int FolderLength_140B429F0(const char* szFolder)
{
    unsigned int nLength = (unsigned int)strlen(szFolder);
    if (nLength != 0 && szFolder[nLength - 1] != '/' && szFolder[nLength - 1] != '\\')
        ++nLength;
    return nLength;
}

// Reads the CDN config, makes the index folder and takes over the config's lists of archives.
// 0x0000000140B429F0
unsigned char sub_0000000140B429F0(Store_140B429F0* pThis)
{
    Tables_140B31EE0 tTables;
    unsigned char nResult = sub_0000000140B41D60(&tTables, pThis->pTact, pThis->tFolder.Text(), pThis->aConfigKey);
    if (nResult != 0)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to load CDN config. Error (%u): %s", (unsigned int)nResult, g_0000000141D1C640[nResult]);
        return nResult;
    }
    const char* szFolder = pThis->tFolder.Text();
    if (FolderLength_140B429F0(szFolder) + (unsigned int)strlen(g_00000001416A72B8) + 1 > 0x30C)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Path '%s' is too long to create index directory.", szFolder);
        return 3;
    }
    char szPath[0x30C];
    sub_0000000140BC6E70(szPath, sizeof(szPath), szFolder, g_00000001416A72B8);
    const SystemError_140B429F0 tError = sub_0000000140BC7800(szPath, true);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B429F0(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to create CDN indices directory '%s'. Error (%u): %s", szPath, tError.nCode, szMessage);
        return 1;
    }
    pThis->tIndexFolder.Assign(szPath, strlen(szPath));
    nResult = sub_0000000140B43060(pThis, &tTables);
    if (nResult != 0)
        return nResult;
    pThis->tArchives = static_cast<Array_140B305F0&&>(tTables.tArchives);
    pThis->tPatchArchives = static_cast<Array_140B305F0&&>(tTables.tPatchArchives);
    return 0;
}
