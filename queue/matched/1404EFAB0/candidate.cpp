struct sub_00000001404F0C10_Key
{
    unsigned long long nLow;
    unsigned long long nHigh;
};

int sub_00000001404FDAB0(void* pTable, sub_00000001404F0C10_Key tKey);   // 0x00000001404FDAB0

struct Listener_1404EFAB0
{
    void* pVtbl;                // 0x00 (session + 0x08)
    char aUnk08[0x4];
    int nState;                 // 0x0C (session + 0x14)
    void* pPeer;                // 0x10 (session + 0x18)
    char aUnk18[0x40];
    char aTable[0x290];         // 0x58 (session + 0x60)
    bool bClosed;               // 0x2E8 (session + 0x2F0)
};

class Session_1404EFAB0
{
public:
    virtual void vfunc00();
    virtual void vfunc08();
    virtual void OnMatched();   // +0x10

    char aUnk08[0xC];
    int nState;                 // 0x14
    void* pPeer;                // 0x18
    char aUnk20[0x40];
    char aTable[0x290];         // 0x60
    bool bClosed;               // 0x2F0
};

// 0x00000001404EFAB0
void sub_00000001404EFAB0(Listener_1404EFAB0* pListener, void* pPeer, sub_00000001404F0C10_Key tKey)
{
    if (pListener->nState == 3 && pListener->pPeer == pPeer && pPeer && !pListener->bClosed)
    {
        if (sub_00000001404FDAB0(pListener->aTable, tKey) == 1)
            ((Session_1404EFAB0*)((char*)pListener - 8))->OnMatched();
    }
}
