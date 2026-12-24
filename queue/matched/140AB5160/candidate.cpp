#include <string.h>

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B543B0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140B543B0

// An operating-system error code.
struct SystemError_140AB5160
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140AB5160(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140AB5160(char* szMessage, unsigned long long nSize, const SystemError_140AB5160& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140AB5160(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140AB5160(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140AB5160(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140AB5160(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140B543B0(szMessage, nSize, tError.nCode);
}

struct Hooks_140AC6E00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
    void* (*pfnAlloc)(void* pContext, unsigned long long nFlags, unsigned long long nSize, int nAlign, bool bZero, const char* szFile, int nLine);   // 0x08
    void* pContext;                                                                                                                                  // 0x10
};
Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0
// iblis: differs callers use the adapter through its allocator interface (Free at slot 4, pfnAlloc and pContext at 0x08/0x10)
Hooks_140AC6E00* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0
// iblis: differs this unit's own types for the same values
extern const char g_000000014168ACD0[];   // 0x000000014168ACD0

struct Owner_0000000140AB4570;
struct Object_0000000140AB4570
{
    const void* pVtbl;                  // 0x00
    Owner_0000000140AB4570* pOwner;     // 0x08
    char unk0x10[0x50];
    Object_0000000140AB4570(Owner_0000000140AB4570* pOwnerIn);   // 0x0000000140AB4570
};

struct Array_140AA1BC0
{
    void* pOwner;          // +0x00
    long long nUnk8;       // +0x08
    long long nUnk10;      // +0x10
};
Array_140AA1BC0* sub_0000000140AA1410(Array_140AA1BC0* pRec, void* pOwner);   // 0x0000000140AA1410
void sub_0000000140AA1BC0(Array_140AA1BC0* pRec, int nValue);   // 0x0000000140AA1BC0
// iblis: differs this unit's own types for the same values

struct Reader_140AB45F0
{
    bool Read(const char* pSource, unsigned int nLength);   // 0x0000000140AB45F0
};

// A text on an allocator.  Its helpers keep no pointer to it (noalias), which decides where the image loads its fields.
struct Text_140AB5160
{
    void* pOwner;                       // 0x00
    char* pData;                        // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14

    ~Text_140AB5160();
};
__declspec(noalias) Text_140AB5160* sub_0000000140AAAF60(Text_140AB5160* pText, void* pOwner);   // 0x0000000140AAAF60
// iblis: differs this unit's own types for the same values
__declspec(noalias) void sub_0000000140AA13F0(Text_140AB5160* pText) noexcept;   // 0x0000000140AA13F0
// iblis: differs this unit's own types for the same values
inline Text_140AB5160::~Text_140AB5160() { sub_0000000140AA13F0(this); }

struct FileInfo_140AB5160
{
    unsigned int nFlags;                // 0x00, bit 0: a folder
    unsigned long long nSize;           // 0x08
    long long nCreated;                 // 0x10
    long long nAccessed;                // 0x18
    long long nWritten;                 // 0x20

    bool IsFile() const { return (nFlags & 1) == 0; }
};

// What a flavor file holds.
struct Flavors_140AB5160
{
    void* p00;
    int n08;
    void* p10;
    int n18;
    const char** apNames;               // 0x20
    unsigned int nNames;                // 0x28
    void* p30;
    Flavors_140AB5160() : p00(nullptr), n08(0), p10(nullptr), n18(0), apNames(nullptr), nNames(0), p30(nullptr) {}
    const char* First() const { return nNames > 0 ? apNames[0] : nullptr; }
};

struct Pointers_140AB5160 : Array_140AA1BC0
{
    Pointers_140AB5160(void* pOwnerIn)
    {
        pOwner = pOwnerIn;
        nUnk8 = 0;
        nUnk10 = 0;
        sub_0000000140AA1BC0(this, 0);
    }
};

struct Recs_140AB5160 : Array_140AA1BC0
{
    Recs_140AB5160(void* pOwnerIn) { sub_0000000140AA1410(this, pOwnerIn); }
};

struct DocBase_140AB5160 : Object_0000000140AB4570
{
    DocBase_140AB5160(Owner_0000000140AB4570* pOwnerIn) : Object_0000000140AB4570(pOwnerIn) { pVtbl = g_000000014168ACD0; }
};

struct Doc_140AB5160 : DocBase_140AB5160
{
    Pointers_140AB5160 tArray;          // 0x60
    Recs_140AB5160 tRec;                // 0x78
    Flavors_140AB5160 tFlavors;         // 0x90
    Doc_140AB5160(Owner_0000000140AB4570* pOwnerIn) : DocBase_140AB5160(pOwnerIn), tArray(pOwnerIn), tRec(pOwnerIn) {}
};

struct Destroy_140AB5160
{
    virtual void Destroy(int nFlags);
};

// Builds the flavor document on the shared allocator and reads the text into it; null when the text can't be read.
inline Flavors_140AB5160* ReadFlavors_140AB5160(const Text_140AB5160& tText)
{
    Owner_0000000140AB4570* pOwner = (Owner_0000000140AB4570*)sub_0000000140AB60C0();
    Hooks_140AC6E00* pHooks = sub_0000000140AB60C0();
    Doc_140AB5160* pDoc = (Doc_140AB5160*)pHooks->pfnAlloc(pHooks->pContext, 0, sizeof(Doc_140AB5160), 8, true, "", 0);
    pDoc->Doc_140AB5160::Doc_140AB5160(pOwner);
    Flavors_140AB5160* pResult = &pDoc->tFlavors;
    if (!reinterpret_cast<Reader_140AB45F0*>(pDoc)->Read(tText.pData, tText.nSize))
    {
        Hooks_140AC6E00* pFree = sub_0000000140AB60C0();
        reinterpret_cast<Destroy_140AB5160*>(pDoc)->Destroy(0);
        pFree->Free(pDoc);
        pResult = nullptr;
    }
    return pResult;
}

struct BuildInfo_140AB5160;
struct Build_140AB5160;

struct Install_140AB5160
{
    BuildInfo_140AB5160* pBuilds;       // 0x00
    Flavors_140AB5160* pFlavors;        // 0x08
    Build_140AB5160* pActive;           // 0x10

    Install_140AB5160() : pBuilds(nullptr), pFlavors(nullptr), pActive(nullptr) {}
};

SystemError_140AB5160 sub_0000000140B4C1C0(const char* szPath, FileInfo_140AB5160* pInfo);   // 0x0000000140B4C1C0
// iblis: differs this unit's own types for the same values
__declspec(noalias) int sub_0000000140AB5060(const char* szPath, Text_140AB5160* pText);   // 0x0000000140AB5060
BuildInfo_140AB5160* sub_0000000140AC18E0(const char* pSource, unsigned int nLength);   // 0x0000000140AC18E0
// iblis: differs this unit's own types for the same values
Build_140AB5160* sub_0000000140AC19F0(BuildInfo_140AB5160* pBuilds, const char* szFlavor);   // 0x0000000140AC19F0
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00

// Reads what an install folder says about its builds; the path can be that of the build file itself.
// 0x0000000140AB5160
Install_140AB5160* sub_0000000140AB5160(const char* szInstallPath)
{
    Hooks_140AC6E00* pHooks = sub_0000000140AB60C0();
    Install_140AB5160* pInstall = (Install_140AB5160*)pHooks->pfnAlloc(pHooks->pContext, 0, sizeof(Install_140AB5160), 8, true, "", 0);
    pInstall->Install_140AB5160::Install_140AB5160();
    if (szInstallPath == nullptr || *szInstallPath == 0)
        return pInstall;
    FileInfo_140AB5160 tInfo;
    const SystemError_140AB5160 tError = sub_0000000140B4C1C0(szInstallPath, &tInfo);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140AB5160(szMessage, sizeof(szMessage), tError);
        sub_0000000140B57020("tact", 4, "<>", 0, "Unable to stat install path: '%s'. Error (%u): %s", szInstallPath, tError.nCode, szMessage);
        return pInstall;
    }
    Text_140AB5160 tText;
    sub_0000000140AAAF60(&tText, sub_0000000140AB5FD0());
    if (tInfo.IsFile())
    {
        if (sub_0000000140AB5060(szInstallPath, &tText) == 0)
            pInstall->pBuilds = sub_0000000140AC18E0(tText.pData, tText.nSize);
        if (pInstall->pBuilds)
            pInstall->pActive = sub_0000000140AC19F0(pInstall->pBuilds, nullptr);
        return pInstall;
    }
    char szPath[0x30C];
    sub_0000000140B4CA00(szPath, sizeof(szPath), szInstallPath, ".flavor.info");
    if (sub_0000000140AB5060(szPath, &tText) == 0)
        pInstall->pFlavors = ReadFlavors_140AB5160(tText);
    if (pInstall->pFlavors)
    {
        sub_0000000140B4CA00(szPath, sizeof(szPath), szInstallPath, "..");
        szInstallPath = szPath;
    }
    sub_0000000140B4CA00(szPath, sizeof(szPath), szInstallPath, ".build.info");
    if (sub_0000000140AB5060(szPath, &tText) == 0)
        pInstall->pBuilds = sub_0000000140AC18E0(tText.pData, tText.nSize);
    if (pInstall->pBuilds)
    {
        if (pInstall->pFlavors)
            pInstall->pActive = sub_0000000140AC19F0(pInstall->pBuilds, pInstall->pFlavors->First());
        else
            pInstall->pActive = sub_0000000140AC19F0(pInstall->pBuilds, nullptr);
    }
    return pInstall;
}
