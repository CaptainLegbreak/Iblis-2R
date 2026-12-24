#include <string.h>

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B543B0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140B543B0

// An operating-system error code.
struct SystemError_140AC8A30
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140AC8A30(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140AC8A30(char* szMessage, unsigned long long nSize, const SystemError_140AC8A30& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140AC8A30(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140AC8A30(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140AC8A30(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140AC8A30(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140B543B0(szMessage, nSize, tError.nCode);
}

struct IAllocator_140AB6630
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Element_140AB6630
{
    unsigned long long a[2];
};

struct Container_140AB63A0;
void sub_0000000140AB6310(Container_140AB63A0* pItems, unsigned long long nCount);   // 0x0000000140AB6310
// iblis: differs this unit's own types for the same values

// A growable array of 16-byte elements through the allocator adapter.
struct Array_140AB6630
{
    IAllocator_140AB6630* pAllocator;       // 0x00
    Element_140AB6630* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    ~Array_140AB6630() { pAllocator->Free(pData); }
    __forceinline Array_140AB6630& operator=(Array_140AB6630&& tOther)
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
            sub_0000000140AB6310(reinterpret_cast<Container_140AB63A0*>(this), tOther.nSize);
            Element_140AB6630* pNew = pData;
            unsigned long long nCount = tOther.nSize;
            if (nCount)
                memcpy(pNew, tOther.pData, nCount * sizeof(Element_140AB6630));
            pData = pNew;
            nSize = tOther.nSize;
        }
        return *this;
    }
};

struct Range_140AC8A30
{
    void* pFirst;
    void* pLast;
    void* pEnd;
};

// What a CDN config file holds.
struct Tables_140AB7F20
{
    Array_140AB6630 tArchives;              // 0x00
    Array_140AB6630 tArchiveSizes;          // 0x18
    Array_140AB6630 tPatchArchives;         // 0x30
    Array_140AB6630 tPatchArchiveSizes;     // 0x48
    Range_140AC8A30 tList60;                // 0x60
    Range_140AC8A30 tList78;                // 0x78
    Range_140AC8A30 tList90;                // 0x90
    Range_140AC8A30 tListA8;                // 0xA8

    Tables_140AB7F20();   // 0x0000000140AB7F20
};

// A text that is kept in the object when it is short.
struct String_140B54510
{
    unsigned char nFlags;               // 0x00, bit 0: the text is in the object
    char pad_0001[7];
    union
    {
        const char* pText;              // 0x08
        char aText[8];
    };

    const char* Text() const { return nFlags & 1 ? aText : pText; }
    void Assign(const char* szText, unsigned long long nLength);   // 0x0000000140B54510
};

struct Store_140AC8A30
{
    void* p0000;
    void* pTact;                        // 0x08
    String_140B54510 tFolder;           // 0x10
    char pad_0020[0x10];
    String_140B54510 tIndexFolder;      // 0x30
    char pad_0040[0x10];
    unsigned char aConfigKey[0x10];     // 0x50
    char pad_0060[0x70];
    Array_140AB6630 tArchives;          // 0xD0
    char pad_00E8[0x70];
    Array_140AB6630 tPatchArchives;     // 0x158
};

unsigned char sub_0000000140AC7DA0(Tables_140AB7F20* pTables, void* pTact, const char* szFolder, const unsigned char* pKey);   // 0x0000000140AC7DA0
unsigned char sub_0000000140AC90A0(Store_140AC8A30* pThis, Tables_140AB7F20* pTables);   // 0x0000000140AC90A0
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
SystemError_140AC8A30 sub_0000000140B4D460(const char* szPath, bool bCreateParents);   // 0x0000000140B4D460
// iblis: differs this unit's own types for the same values
extern const char* g_0000000141C2D480[];   // 0x0000000141C2D480
extern const char g_00000001415C1358[];   // 0x00000001415C1358

// The length of a folder with its last separator.
inline unsigned int FolderLength_140AC8A30(const char* szFolder)
{
    unsigned int nLength = (unsigned int)strlen(szFolder);
    if (nLength != 0 && szFolder[nLength - 1] != '/' && szFolder[nLength - 1] != '\\')
        ++nLength;
    return nLength;
}

// Reads the CDN config, makes the index folder and takes over the config's lists of archives.
// 0x0000000140AC8A30
unsigned char sub_0000000140AC8A30(Store_140AC8A30* pThis)
{
    Tables_140AB7F20 tTables;
    unsigned char nResult = sub_0000000140AC7DA0(&tTables, pThis->pTact, pThis->tFolder.Text(), pThis->aConfigKey);
    if (nResult != 0)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Unable to load CDN config. Error (%u): %s", (unsigned int)nResult, g_0000000141C2D480[nResult]);
        return nResult;
    }
    const char* szFolder = pThis->tFolder.Text();
    if (FolderLength_140AC8A30(szFolder) + (unsigned int)strlen(g_00000001415C1358) + 1 > 0x30C)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Path '%s' is too long to create index directory.", szFolder);
        return 3;
    }
    char szPath[0x30C];
    sub_0000000140B4CA00(szPath, sizeof(szPath), szFolder, g_00000001415C1358);
    const SystemError_140AC8A30 tError = sub_0000000140B4D460(szPath, true);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140AC8A30(szMessage, sizeof(szMessage), tError);
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to create CDN indices directory '%s'. Error (%u): %s", szPath, tError.nCode, szMessage);
        return 1;
    }
    pThis->tIndexFolder.Assign(szPath, strlen(szPath));
    nResult = sub_0000000140AC90A0(pThis, &tTables);
    if (nResult != 0)
        return nResult;
    pThis->tArchives = static_cast<Array_140AB6630&&>(tTables.tArchives);
    pThis->tPatchArchives = static_cast<Array_140AB6630&&>(tTables.tPatchArchives);
    return 0;
}
