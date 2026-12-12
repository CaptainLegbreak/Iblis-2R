struct sub_0000000140BABB50_Queue
{
    char unk0x00[0x38];             // +0x00
    unsigned long long nPending;    // +0x38
    unsigned long long nActive;     // +0x40
    char unk0x48[0x10];             // +0x48
    bool bPaused;                   // +0x58
};

struct sub_0000000140BABB50_Slot
{
    sub_0000000140BABB50_Queue* pQueue;     // +0x00
    bool bValid;                            // +0x08
    char unk0x09[0x0F];                     // +0x09
};

struct sub_0000000140BABB50_Object
{
    char unk0x00[0x280];                    // +0x00
    sub_0000000140BABB50_Slot aSlots[1];    // +0x280
};

// 0x0000000140BABB50
bool sub_0000000140BABB50(sub_0000000140BABB50_Object* pObject, int nSlot)
{
    const sub_0000000140BABB50_Slot& tSlot = pObject->aSlots[nSlot];
    if (tSlot.bValid)
    {
        sub_0000000140BABB50_Queue* pQueue = tSlot.pQueue;
        if (pQueue->nActive > 0 || (pQueue->nPending > 0 && !pQueue->bPaused))
        {
            return true;
        }
    }
    return false;
}
