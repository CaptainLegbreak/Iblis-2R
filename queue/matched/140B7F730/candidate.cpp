extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558
typedef void (*FreeFunc_140B7F730)(void* pMemory);
extern FreeFunc_140B7F730 gpfn_0000000141997548;   // 0x0000000141997548

struct MimeState_140B7F730
{
    int nState;                         // 0x00
    void* pPtr;                         // 0x08
    long long nOffset;                  // 0x10
};

struct Mime_140B7F730
{
    void* pEasy;                        // 0x00
    void* pParent;                      // 0x08
    void* pFirstPart;                   // 0x10
    void* pLastPart;                    // 0x18
    char szBoundary[24 + 16 + 1];       // 0x20
    MimeState_140B7F730 tState;         // 0x50
};

int sub_0000000140BA04F0(void* pEasy, unsigned char* pBuffer, unsigned long long nSize);   // 0x0000000140BA04F0

static void MimeSetState(MimeState_140B7F730* pState, int nState, void* pPtr)
{
    pState->nState = nState;
    pState->pPtr = pPtr;
    pState->nOffset = 0;
}

// Allocates a MIME structure for pEasy with a boundary of 24 dashes and 16 random hex digits (libcurl's curl_mime_init).
// 0x0000000140B7F730
Mime_140B7F730* sub_0000000140B7F730(void* pEasy)
{
    Mime_140B7F730* pMime = (Mime_140B7F730*)gpfn_0000000141998558(sizeof(Mime_140B7F730));
    if (pMime)
    {
        pMime->pEasy = pEasy;
        pMime->pParent = 0;
        pMime->pFirstPart = 0;
        pMime->pLastPart = 0;
        memset(pMime->szBoundary, '-', 24);
        if (sub_0000000140BA04F0(pEasy, (unsigned char*)&pMime->szBoundary[24], 16 + 1))
        {
            gpfn_0000000141997548(pMime);
            return 0;
        }
        MimeSetState(&pMime->tState, 0, 0);
    }
    return pMime;
}
