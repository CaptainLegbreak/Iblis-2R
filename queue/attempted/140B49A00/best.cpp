#include <new>
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Adapter_140B2F040
{
    void* pVtbl;                        // 0x00
    void* (*pfAlloc)(void* pContext, void* pUnknown, unsigned long long nSize, unsigned int nAlignment, bool bThrow, const char* szFile, int nLine);   // 0x08
    void* pContext;                     // 0x10
};
Adapter_140B2F040* sub_0000000140B2F040();   // 0x0000000140B2F040


struct Key_140B49A00
{
    unsigned long long a[2];
};
extern const Key_140B49A00 g_00000001416A71B0;   // 0x00000001416A71B0

struct Link_140B49A00
{
    Link_140B49A00* pNext;
    Link_140B49A00* pPrev;
    Link_140B49A00() { pNext = this; pPrev = this; }
};

// A download that waits in the tact instance's queue.
struct Request_140B49A00
{
    unsigned long long n00;             // 0x00
    Link_140B49A00 tLink;               // 0x08
    int nIndex = -1;                    // 0x18
    void* p20 = nullptr;                     // 0x20
    Key_140B49A00 tKey = g_00000001416A71B0;   // 0x28
    unsigned char nFlags = 0;           // 0x38
    void* pOwner = nullptr;            // 0x40
    unsigned long long nOffset = 0;     // 0x48
    unsigned int nSize = 0;             // 0x50
    unsigned int nPriority = 0;         // 0x54

    void Set(unsigned char nNewFlags, unsigned int nNewSize, unsigned long long nNewOffset, const Key_140B49A00& tNewKey, void* pNewOwner)
    {
        tKey = tNewKey;
        nFlags = nNewFlags;
        pOwner = pNewOwner;
        nOffset = nNewOffset;
        nSize = nNewSize;
    }
};

struct Tact_140B49A00;
struct Set_140B49A00;
void sub_0000000140B35C40(void* pSet, void* pData);   // 0x0000000140B35C40
extern const char* g_0000000141D1C640[];   // 0x0000000141D1C640

struct Tact_140B49A00
{
    char pad_0000[0x450];
    char tDownloads[1];                 // 0x450
};

struct Extra_140B49A00
{
    void* p;
};
struct Streamer_140B49A00;
struct FileStreamer_140B49A00
{
    unsigned char Prepare(Tact_140B49A00* pTact, const unsigned char* pKey, unsigned char nKind, unsigned int nKeySize, unsigned int nFileSize, unsigned int nOffset, unsigned int nSize, const char* szEncoding,
        const void* pHeader, unsigned int nHeader, int nUnused, Streamer_140B49A00* pOwner, Extra_140B49A00 tExtra, unsigned char nMode);   // 0x0000000140B54760
};

struct Streamer_140B49A00
{
    char pad_0000[0x10];
    Tact_140B49A00* pTact;              // 0x10
    char pad_0018[0x28];
    char t40[8];                        // 0x40
    unsigned char nState;               // 0x48
    char pad_0049[0x1F];
    unsigned int nFileSize;             // 0x68
    unsigned char aKey[0x10];           // 0x6C
    unsigned int nKeySize;              // 0x7C
    const char* szEncoding;             // 0x80
    unsigned char nKind;                // 0x88
    char pad_0089[0x0F];
    Key_140B49A00 tKey;                 // 0x98
    unsigned long long nBase;           // 0xA8
    unsigned int nOffset;               // 0xB0
    unsigned int nSize;                 // 0xB4
    char pad_00B8[4];
    unsigned int nHeader;               // 0xBC
    Extra_140B49A00 tExtra;             // 0xC0
    char pad_00C8[8];
    unsigned int nPriority;             // 0xD0
    char pad_00D4[4];
    const void* pHeader;                // 0xD8
    bool bRaw;                          // 0xE0
    char pad_00E1[7];
    FileStreamer_140B49A00 tFile;       // 0xE8
    char pad_00E9[0x1EF];
    bool bStarted;                      // 0x2D8
    char pad_02D9[7];
    Request_140B49A00* pRequest;        // 0x2E0
};

inline Request_140B49A00* NewRequest()
{
    Adapter_140B2F040* const pAllocator = sub_0000000140B2F040();
    return new (pAllocator->pfAlloc(pAllocator->pContext, nullptr, sizeof(Request_140B49A00), 8, false, "", 0)) Request_140B49A00();
}

// Prepares the file streamer and puts its download into the tact instance's queue.
// 0x0000000140B49A00
unsigned char sub_0000000140B49A00(Streamer_140B49A00* pThis)
{
    const unsigned char nError = pThis->tFile.Prepare(pThis->pTact, pThis->aKey, pThis->nKind, pThis->nKeySize, pThis->nFileSize, pThis->nOffset, pThis->nSize, pThis->szEncoding,
        pThis->pHeader, pThis->pHeader ? pThis->nHeader : 0, 0, pThis, pThis->tExtra, pThis->bRaw);
    if (nError != 0)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to prepare file streamer. Error (%u): %s", (unsigned int)nError, g_0000000141D1C640[nError]);
        return nError;
    }
    pThis->pRequest = NewRequest();
    pThis->pRequest->Set(pThis->bRaw ? 2 : 0, pThis->nSize, pThis->nBase + pThis->nOffset, pThis->tKey, pThis->t40);
    pThis->pRequest->nPriority = pThis->nPriority;
    pThis->nState = 2;
    pThis->bStarted = true;
    sub_0000000140B35C40(pThis->pTact->tDownloads, pThis->pRequest);
    return 0;
}
