struct sub_00000001404F0C10_Key
{
    unsigned long long nLow;
    unsigned long long nHigh;
};

int sub_00000001404FDAB0(void* pTable, sub_00000001404F0C10_Key tKey);   // 0x00000001404FDAB0

class sub_00000001404F0C10_Session
{
public:
    virtual void vfunc00();
    virtual void vfunc08();
    virtual void OnMatched();   // +0x10

    char aUnk08[0xC];
    int nState;                 // 0x14
    char aUnk18[0x48];
    char aTable[0x290];         // 0x60
    bool bClosed;               // 0x2F0
};

struct sub_00000001404F0C10_Object
{
    char aUnk00[0x20060];
    sub_00000001404F0C10_Session tSession;   // 0x20060
};

// 0x00000001404F0C10
void sub_00000001404F0C10(sub_00000001404F0C10_Object* pObject, int nChannel, sub_00000001404F0C10_Key tKey)
{
    if (nChannel != 0)
        return;
    sub_00000001404F0C10_Session* pSession = &pObject->tSession;
    if (pSession->nState == 1 && !pSession->bClosed)
    {
        if (sub_00000001404FDAB0(pSession->aTable, tKey) == 1)
            pSession->OnMatched();
    }
}
