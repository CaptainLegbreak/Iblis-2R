// Appends one entry to a fixed list: the source's handle, marked present, with its state moved on from 2 to 3 or set to 1.
struct sub_000000014092BCB0_Entry
{
    void* pHandle;          // +0x00
    char unk0x08[0x08];
    unsigned char bPresent; // +0x10
    unsigned char nState;   // +0x11
    char unk0x12[0x1E];
};

struct sub_000000014092BCB0_List
{
    unsigned int nCount;                        // +0x00
    char unk0x04[0x2C];
    sub_000000014092BCB0_Entry aEntries[1];     // +0x30
};

struct sub_000000014092BCB0_Inner
{
    char unk0x00[0x08];
    void* pHandle;   // +0x08
};

struct sub_000000014092BCB0_Middle
{
    char unk0x00[0x08];
    sub_000000014092BCB0_Inner* pInner;   // +0x08
};

struct sub_000000014092BCB0_Source
{
    char unk0x00[0x08];
    sub_000000014092BCB0_Middle* pMiddle;   // +0x08
};

// 0x000000014092BCB0
void sub_000000014092BCB0(sub_000000014092BCB0_Source* pThis, void* pUnused, sub_000000014092BCB0_List* pList)
{
    void* pHandle = pThis->pMiddle->pInner->pHandle;
    sub_000000014092BCB0_Entry* pEntryLocal = &pList->aEntries[pList->nCount++];
    sub_000000014092BCB0_Entry*& pEntry = pEntryLocal;
    pEntry->pHandle = pHandle;
    pEntry->bPresent = 1;
    pEntry->nState = pEntry->nState != 2 ? 1 : 3;
}
