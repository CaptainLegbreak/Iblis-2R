
#include <cstring>

struct Table140B8C3A0
{
    char unk0x00[0x10];
    unsigned int dwFlags;                   // 0x10
    unsigned long long nBufferSize;         // 0x18
};

struct Buffer_140B11780
{
    int nState;                             // 0x00
    void* pData;                            // 0x08
    bool bBusy;                             // 0x10
};

struct Owner_140B11780
{
    char unk0x00[0x278];
    Buffer_140B11780 tPending;              // 0x278
    char unk0x290[0x18];
    Buffer_140B11780 tCurrent;              // 0x2A8
};

extern Table140B8C3A0* g_00000001418A9348;   // 0x00000001418A9348

// 0x0000000140B11780
int sub_0000000140B11780(Owner_140B11780* pOwner)
{
    if (pOwner->tPending.nState == 2 && !pOwner->tCurrent.bBusy)
    {
        Table140B8C3A0* pConfig = g_00000001418A9348;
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
