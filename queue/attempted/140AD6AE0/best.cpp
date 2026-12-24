// 0x0000000140AD6AE0  start a read request: resolve its key in the CDN index (unless told not to) and queue it
struct Key_140AD0460
{
    unsigned long long a[2];
};

struct Storage_140AD0460
{
    unsigned char Find(const Key_140AD0460* pKey, bool bFirst, bool bSecond, Key_140AD0460* pOut, unsigned long long* pSize);   // 0x0000000140AD0460
};

typedef void (*Callback_0000000140AD6C40)(void* pContext, void* pOwner, void* pUser);
void sub_0000000140ACD8F0(void* pPool, int nHandle);   // 0x0000000140ACD8F0
extern const Key_140AD0460 g_00000001415C1548;   // 0x00000001415C1548

struct RequestHead_140AD6AE0
{
    char unk0x00[0x10];
    char* pOwner;                           // 0x10
    void* pUser;                            // 0x18
    Callback_0000000140AD6C40 pfnDone;      // 0x20
    void* pContext;                         // 0x28
    unsigned char nState;                   // 0x30
    unsigned char nSubState;                // 0x31
    char unk0x32[0x40 - 0x32];
};

struct RequestTask_140AD6AE0
{
    unsigned char unk0x00[8];
    unsigned char nStage;                   // 0x48
    char unk0x49[0x37];
};

struct Request_0000000140AD6C40 : RequestHead_140AD6AE0, RequestTask_140AD6AE0
{
    Key_140AD0460 tKey;                     // 0x78
    unsigned char nMode;                    // 0x88
    char unk0x89[7];
    RequestTask_140AD6AE0* pTask;           // 0x90
    unsigned long long nSize;               // 0x98
    int nPriority;                          // 0xA0
    char unkA4[0xC];
    unsigned long long nOffset;             // 0xB0
    unsigned long long nLength;             // 0xB8
    int nHandle;                            // 0xC0
};

void sub_0000000140AD6C40(Request_0000000140AD6C40* pRequest, unsigned char nState);   // 0x0000000140AD6C40
struct Request_0000000140AD6CB0;
void sub_0000000140AD6CB0(Request_0000000140AD6CB0* pRequest);   // 0x0000000140AD6CB0

static inline void Finish_140AD6AE0(Request_0000000140AD6C40* pRequest, unsigned char nState)
{
    pRequest->nStage = 3;
    if (pRequest->nHandle)
    {
        sub_0000000140ACD8F0(pRequest->pOwner + 0x460, pRequest->nHandle);
        pRequest->nHandle = 0;
    }
    pRequest->nState = nState;
    pRequest->nSubState = 0;
    if (pRequest->pfnDone)
        pRequest->pfnDone(pRequest->pContext, pRequest->pOwner, pRequest->pUser);
}

// 0x0000000140AD6AE0
void sub_0000000140AD6AE0(Request_0000000140AD6C40* pRequest, const Key_140AD0460* pKey, bool bFirst, int nUnused, int nPriority,
                          unsigned char nMode, unsigned long long nOffset, unsigned long long nLength)
{
    if (!pRequest->pOwner[0x88C])
    {
        Finish_140AD6AE0(pRequest, 5);
        return;
    }
    pRequest->nOffset = nOffset;
    pRequest->nLength = nLength;
    Key_140AD0460 tKey;
    unsigned long long nSize;
    if (nMode & 0xFD)
    {
        tKey = *pKey;
        nSize = 0;
    }
    else
    {
        pRequest->nStage = 1;
        Key_140AD0460 tFound = g_00000001415C1548;
        unsigned long long nFoundSize = 0;
        if (((Storage_140AD0460*)(pRequest->pOwner))->Find(pKey, bFirst, nMode == 2, &tFound, &nFoundSize))
        {
            sub_0000000140AD6C40(pRequest, 7);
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
    sub_0000000140AD6CB0((Request_0000000140AD6CB0*)pRequest);
}
