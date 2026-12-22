struct Shared_140B38480;
void sub_0000000140B388B0(Shared_140B38480* pObject, bool bFlag);   // 0x0000000140B388B0

typedef void (*Done_140B387A0)(Shared_140B38480* pObject, bool bFlag);

struct Source_140B387A0
{
    char pad00[0x20];
    void* pHandle;                          // 0x20
};

struct Engine_140B387A0
{
    char pad000[0x338];
    char tQueue[8];                         // 0x338
};

void sub_0000000140B34550(void* pQueue, void* pKey, unsigned char nKind, void* pTarget, int nPriority, void* pHandle,
                          int* pState, void* pRange, void* pData, bool bPartial, unsigned char nMode, unsigned int nFlags,
                          Done_140B387A0 pfnDone, void* pContext, void* pResult, void* pExtra);   // 0x0000000140B34550

// A read request.
struct Read_140B387A0
{
    char pad000[0x10];
    Engine_140B387A0* pEngine;              // 0x10
    char pad018[0x50 - 0x18];
    unsigned char nStage;                   // 0x50
    char pad051[0x6C - 0x51];
    char tKey[0x10];                        // 0x6C
    int nTotal;                             // 0x7C
    void* pTarget;                          // 0x80
    unsigned char nKind;                    // 0x88
    char pad089[0x98 - 0x89];
    void* pEnd;                             // 0x98
    char pad0A0[0xAC - 0xA0];
    unsigned char nMode;                    // 0xAC
    char pad0AD[0xB0 - 0xAD];
    unsigned int nFlags;                    // 0xB0
    char pad0B4[0xB8 - 0xB4];
    int nPriority;                          // 0xB8
    char pad0BC[0xC0 - 0xBC];
    char tResult[0x10];                     // 0xC0
    void* pData;                            // 0xD0
    Source_140B387A0* pSource;              // 0xD8
    char pad0E0[0xE4 - 0xE0];
    int nState;                             // 0xE4
    int nDone;                              // 0xE8
    char tRange[0xC];                       // 0xEC
    char tExtra[8];                         // 0xF8

    bool sub_0000000140B387A0();
};

// Queues the read on the engine (stage 5), as a partial read unless it is complete; the data's first-chunk flag stays
// only when the data ends where the request does.
// 0x0000000140B387A0
bool Read_140B387A0::sub_0000000140B387A0()
{
    bool bPartial = !(nState == 0 && nDone == nTotal);
    unsigned int nQueueFlags = nFlags;
    if (pData != pEnd)
        nQueueFlags &= ~1u;
    nStage = 5;
    Source_140B387A0* pFrom = pSource;
    void* pHandle = pFrom ? pFrom->pHandle : nullptr;
    sub_0000000140B34550(pEngine->tQueue, tKey, nKind, pTarget, nPriority, pHandle, &nState, tRange, pData, bPartial,
                         nMode, nQueueFlags, sub_0000000140B388B0, this, tResult, tExtra);
    return false;
}
