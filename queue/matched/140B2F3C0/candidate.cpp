#include <string.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B2F3C0
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B2F3C0(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B2F3C0(char* szMessage, unsigned long long nSize, const SystemError_140B2F3C0& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B2F3C0(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B2F3C0(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B2F3C0(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B2F3C0(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

struct Hooks_140B40DC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
    void* (*pfnAlloc)(void* pContext, unsigned long long nFlags, unsigned long long nSize, int nAlign, bool bZero, const char* szFile, int nLine);   // 0x08
    void* pContext;                                                                                                                                  // 0x10
};
Hooks_140B40DC0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0
// iblis: differs callers use the adapter through its allocator interface (Free at slot 4, pfnAlloc and pContext at 0x08/0x10)
Hooks_140B40DC0* sub_0000000140B2F040();   // 0x0000000140B2F040
// iblis: differs this unit's own types for the same values
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern const char g_0000000141777FE8[];   // 0x0000000141777FE8

struct Owner_0000000140B2E550;
struct Object_0000000140B2E550
{
    const void* pVtbl;                  // 0x00
    Owner_0000000140B2E550* pOwner;     // 0x08
    char unk0x10[0x50];
    Object_0000000140B2E550(Owner_0000000140B2E550* pOwnerIn);   // 0x0000000140B2E550
};

struct Rec140B1B2E0
{
    void* pOwner;          // +0x00
    long long nUnk8;       // +0x08
    long long nUnk10;      // +0x10
};
Rec140B1B2E0* sub_0000000140B1B2E0(Rec140B1B2E0* pRec, void* pOwner);   // 0x0000000140B1B2E0
void sub_0000000140B1BA90(Rec140B1B2E0* pRec, int nValue);   // 0x0000000140B1BA90
// iblis: differs this unit's own types for the same values

struct Reader_140B2E5D0
{
    bool Read(const char* pSource, unsigned int nLength);   // 0x0000000140B2E5D0
};

// A text on an allocator.  Its helpers keep no pointer to it (noalias), which decides where the image loads its fields.
struct Text_140B2F3C0
{
    void* pOwner;                       // 0x00
    char* pData;                        // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14

    ~Text_140B2F3C0();
};
__declspec(noalias) Text_140B2F3C0* sub_0000000140B24F60(Text_140B2F3C0* pText, void* pOwner);   // 0x0000000140B24F60
// iblis: differs this unit's own types for the same values
__declspec(noalias) void sub_0000000140B1B2C0(Text_140B2F3C0* pText) noexcept;   // 0x0000000140B1B2C0
// iblis: differs this unit's own types for the same values
inline Text_140B2F3C0::~Text_140B2F3C0() { sub_0000000140B1B2C0(this); }

struct FileInfo_140B2F3C0
{
    unsigned int nFlags;                // 0x00, bit 0: a folder
    unsigned long long nSize;           // 0x08
    long long nCreated;                 // 0x10
    long long nAccessed;                // 0x18
    long long nWritten;                 // 0x20

    bool IsFile() const { return (nFlags & 1) == 0; }
};

// What a flavor file holds.
struct Flavors_140B2F3C0
{
    void* p00;
    int n08;
    void* p10;
    int n18;
    const char** apNames;               // 0x20
    unsigned int nNames;                // 0x28
    void* p30;
    Flavors_140B2F3C0() : p00(nullptr), n08(0), p10(nullptr), n18(0), apNames(nullptr), nNames(0), p30(nullptr) {}
    const char* First() const { return nNames > 0 ? apNames[0] : nullptr; }
};

struct Pointers_140B2F3C0 : Rec140B1B2E0
{
    Pointers_140B2F3C0(void* pOwnerIn)
    {
        pOwner = pOwnerIn;
        nUnk8 = 0;
        nUnk10 = 0;
        sub_0000000140B1BA90(this, 0);
    }
};

struct Recs_140B2F3C0 : Rec140B1B2E0
{
    Recs_140B2F3C0(void* pOwnerIn) { sub_0000000140B1B2E0(this, pOwnerIn); }
};

struct DocBase_140B2F3C0 : Object_0000000140B2E550
{
    DocBase_140B2F3C0(Owner_0000000140B2E550* pOwnerIn) : Object_0000000140B2E550(pOwnerIn) { pVtbl = g_0000000141777FE8; }
};

struct Doc_140B2F3C0 : DocBase_140B2F3C0
{
    Pointers_140B2F3C0 tArray;          // 0x60
    Recs_140B2F3C0 tRec;                // 0x78
    Flavors_140B2F3C0 tFlavors;         // 0x90
    Doc_140B2F3C0(Owner_0000000140B2E550* pOwnerIn) : DocBase_140B2F3C0(pOwnerIn), tArray(pOwnerIn), tRec(pOwnerIn) {}
};

struct Destroy_140B2F3C0
{
    virtual void Destroy(int nFlags);
};

// Builds the flavor document on the shared allocator and reads the text into it; null when the text can't be read.
inline Flavors_140B2F3C0* ReadFlavors_140B2F3C0(const Text_140B2F3C0& tText)
{
    Owner_0000000140B2E550* pOwner = (Owner_0000000140B2E550*)sub_0000000140B2F0D0();
    Hooks_140B40DC0* pHooks = sub_0000000140B2F0D0();
    Doc_140B2F3C0* pDoc = (Doc_140B2F3C0*)pHooks->pfnAlloc(pHooks->pContext, 0, sizeof(Doc_140B2F3C0), 8, true, g_00000001415F6C40, 0);
    pDoc->Doc_140B2F3C0::Doc_140B2F3C0(pOwner);
    Flavors_140B2F3C0* pResult = &pDoc->tFlavors;
    if (!reinterpret_cast<Reader_140B2E5D0*>(pDoc)->Read(tText.pData, tText.nSize))
    {
        Hooks_140B40DC0* pFree = sub_0000000140B2F0D0();
        reinterpret_cast<Destroy_140B2F3C0*>(pDoc)->Destroy(0);
        pFree->Free(pDoc);
        pResult = nullptr;
    }
    return pResult;
}

struct BuildInfo_140B2F3C0;
struct Build_140B2F3C0;

struct Install_140B2F3C0
{
    BuildInfo_140B2F3C0* pBuilds;       // 0x00
    Flavors_140B2F3C0* pFlavors;        // 0x08
    Build_140B2F3C0* pActive;           // 0x10

    Install_140B2F3C0() : pBuilds(nullptr), pFlavors(nullptr), pActive(nullptr) {}
};

SystemError_140B2F3C0 sub_0000000140BC6560(const char* szPath, FileInfo_140B2F3C0* pInfo);   // 0x0000000140BC6560
// iblis: differs this unit's own types for the same values
__declspec(noalias) int sub_0000000140B2F2C0(const char* szPath, Text_140B2F3C0* pText);   // 0x0000000140B2F2C0
BuildInfo_140B2F3C0* sub_0000000140B3B8A0(const char* pSource, unsigned int nLength);   // 0x0000000140B3B8A0
// iblis: differs this unit's own types for the same values
Build_140B2F3C0* sub_0000000140B3B9B0(BuildInfo_140B2F3C0* pBuilds, const char* szFlavor);   // 0x0000000140B3B9B0
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70

// Reads what an install folder says about its builds; the path can be that of the build file itself.
// 0x0000000140B2F3C0
Install_140B2F3C0* sub_0000000140B2F3C0(const char* szInstallPath)
{
    Hooks_140B40DC0* pHooks = sub_0000000140B2F0D0();
    Install_140B2F3C0* pInstall = (Install_140B2F3C0*)pHooks->pfnAlloc(pHooks->pContext, 0, sizeof(Install_140B2F3C0), 8, true, g_00000001415F6C40, 0);
    pInstall->Install_140B2F3C0::Install_140B2F3C0();
    if (szInstallPath == nullptr || *szInstallPath == 0)
        return pInstall;
    FileInfo_140B2F3C0 tInfo;
    const SystemError_140B2F3C0 tError = sub_0000000140BC6560(szInstallPath, &tInfo);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B2F3C0(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to stat install path: '%s'. Error (%u): %s", szInstallPath, tError.nCode, szMessage);
        return pInstall;
    }
    Text_140B2F3C0 tText;
    sub_0000000140B24F60(&tText, sub_0000000140B2F040());
    if (tInfo.IsFile())
    {
        if (sub_0000000140B2F2C0(szInstallPath, &tText) == 0)
            pInstall->pBuilds = sub_0000000140B3B8A0(tText.pData, tText.nSize);
        if (pInstall->pBuilds)
            pInstall->pActive = sub_0000000140B3B9B0(pInstall->pBuilds, nullptr);
        return pInstall;
    }
    char szPath[0x30C];
    sub_0000000140BC6E70(szPath, sizeof(szPath), szInstallPath, ".flavor.info");
    if (sub_0000000140B2F2C0(szPath, &tText) == 0)
        pInstall->pFlavors = ReadFlavors_140B2F3C0(tText);
    if (pInstall->pFlavors)
    {
        sub_0000000140BC6E70(szPath, sizeof(szPath), szInstallPath, "..");
        szInstallPath = szPath;
    }
    sub_0000000140BC6E70(szPath, sizeof(szPath), szInstallPath, ".build.info");
    if (sub_0000000140B2F2C0(szPath, &tText) == 0)
        pInstall->pBuilds = sub_0000000140B3B8A0(tText.pData, tText.nSize);
    if (pInstall->pBuilds)
    {
        if (pInstall->pFlavors)
            pInstall->pActive = sub_0000000140B3B9B0(pInstall->pBuilds, pInstall->pFlavors->First());
        else
            pInstall->pActive = sub_0000000140B3B9B0(pInstall->pBuilds, nullptr);
    }
    return pInstall;
}
