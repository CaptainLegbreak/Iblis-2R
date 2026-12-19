extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct Table140B8C3A0
{
    char unk0x00[0x10];
    unsigned int dwFlags;                   // 0x10
    unsigned long long nBufferSize;         // 0x18
};

struct Buffer_140B8B6F0
{
    int nState;                             // 0x00
    void* pData;                            // 0x08
    bool bBusy;                             // 0x10
};

struct Owner_140B8B6F0
{
    char unk0x00[0x278];
    Buffer_140B8B6F0 tPending;              // 0x278
    char unk0x290[0x18];
    Buffer_140B8B6F0 tCurrent;              // 0x2A8
};

extern Table140B8C3A0* g_0000000141998608;   // 0x0000000141998608

// 0x0000000140B8B6F0
int sub_0000000140B8B6F0(Owner_140B8B6F0* pOwner)
{
    if (pOwner->tPending.nState == 2 && !pOwner->tCurrent.bBusy)
    {
        Table140B8C3A0* pConfig = g_0000000141998608;
        if (!(pConfig->dwFlags & 0x10))
            return 4;

        void* pData = pOwner->tCurrent.pData;
        pOwner->tCurrent = pOwner->tPending;
        memset(&pOwner->tPending, 0, sizeof(pOwner->tPending));
        memset(pData, 0, pConfig->nBufferSize);
        pOwner->tPending.pData = pData;
    }
    return 0;
}
