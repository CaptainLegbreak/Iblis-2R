// 0x0000000140B50A40  start a read request: resolve its key in the CDN index (unless told not to) and queue it
struct Key_140B4A3C0
{
    unsigned long long a[2];
};

struct Storage_140B4A3C0
{
    unsigned char Find(const Key_140B4A3C0* pKey, bool bFirst, bool bSecond, Key_140B4A3C0* pOut, unsigned long long* pSize);   // 0x0000000140B4A3C0
};

typedef void (*Callback_0000000140B50BA0)(void* pContext, void* pOwner, void* pUser);
void sub_0000000140B47850(void* pPool, int nHandle);   // 0x0000000140B47850
extern const Key_140B4A3C0 g_00000001416A74B8;   // 0x00000001416A74B8

struct RequestHead_140B50A40
{
    char unk0x00[0x10];
    char* pOwner;                           // 0x10
    void* pUser;                            // 0x18
    Callback_0000000140B50BA0 pfnDone;      // 0x20
    void* pContext;                         // 0x28
    unsigned char nState;                   // 0x30
    unsigned char nSubState;                // 0x31
    char unk0x32[0x40 - 0x32];
};

struct RequestTask_140B50A40
{
    unsigned char unk0x00[8];
    unsigned char nStage;                   // 0x48
    char unk0x49[0x37];
};

struct Request_0000000140B50BA0 : RequestHead_140B50A40, RequestTask_140B50A40
{
    Key_140B4A3C0 tKey;                     // 0x78
    unsigned char nMode;                    // 0x88
    char unk0x89[7];
    RequestTask_140B50A40* pTask;           // 0x90
    unsigned long long nSize;               // 0x98
    int nPriority;                          // 0xA0
    char unkA4[0xC];
    unsigned long long nOffset;             // 0xB0
    unsigned long long nLength;             // 0xB8
    int nHandle;                            // 0xC0
};

void sub_0000000140B50BA0(Request_0000000140B50BA0* pRequest, unsigned char nState);   // 0x0000000140B50BA0
struct Request_0000000140B50C10;
void sub_0000000140B50C10(Request_0000000140B50C10* pRequest);   // 0x0000000140B50C10

static inline void Finish_140B50A40(Request_0000000140B50BA0* pRequest, unsigned char nState)
{
    pRequest->nStage = 3;
    if (pRequest->nHandle)
    {
        sub_0000000140B47850(pRequest->pOwner + 0x460, pRequest->nHandle);
        pRequest->nHandle = 0;
    }
    pRequest->nState = nState;
    pRequest->nSubState = 0;
    if (pRequest->pfnDone)
        pRequest->pfnDone(pRequest->pContext, pRequest->pOwner, pRequest->pUser);
}

// 0x0000000140B50A40
void sub_0000000140B50A40(Request_0000000140B50BA0* pRequest, const Key_140B4A3C0* pKey, bool bFirst, int nUnused, int nPriority,
                          unsigned char nMode, unsigned long long nOffset, unsigned long long nLength)
{
    if (!pRequest->pOwner[0x88C])
    {
        Finish_140B50A40(pRequest, 5);
        return;
    }
    pRequest->nOffset = nOffset;
    pRequest->nLength = nLength;
    Key_140B4A3C0 tKey;
    unsigned long long nSize;
    if (nMode & 0xFD)
    {
        tKey = *pKey;
        nSize = 0;
    }
    else
    {
        pRequest->nStage = 1;
        Key_140B4A3C0 tFound = g_00000001416A74B8;
        unsigned long long nFoundSize = 0;
        if (((Storage_140B4A3C0*)(pRequest->pOwner))->Find(pKey, bFirst, nMode == 2, &tFound, &nFoundSize))
        {
            sub_0000000140B50BA0(pRequest, 7);
            return;
        }
        tKey = tFound;
        nSize = nFoundSize;
    }
    pRequest->tKey = tKey;
    pRequest->nMode = nMode;
    pRequest->pTask = pRequest;
    pRequest->nSize = nSize;
    pRequest->nPriority = nPriority;
    pRequest->nStage = 2;
    sub_0000000140B50C10((Request_0000000140B50C10*)pRequest);
}
