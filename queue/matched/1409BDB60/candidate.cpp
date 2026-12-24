void sub_00000001409C4B20(char* pOuter);   // 0x00000001409C4B20

struct Resource_1409BC690
{
    void* pVtable;
    void* pData;                            // 0x08
};

void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20

struct Buffer_1409BDB60
{
    char _unk0x00[0x10];
    unsigned long long nAddress;            // 0x10
    char _unk0x18[0x48];
    Resource_1409BC690* pResource;          // 0x60
};

struct CopyArgs_1409BDB60
{
    Buffer_1409BDB60* pSource;              // 0x00
    unsigned int nSourceOffset;             // 0x08
    char _unk0x0C[4];
    Buffer_1409BDB60* pDest;                // 0x10
    unsigned int nDestOffset;               // 0x18
    unsigned char nFlags;                   // 0x1C
};

struct CommandList_1409BDB60
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63();
    virtual void Slot64(); virtual void Slot65(); virtual void Slot66(); virtual void Slot67();
    virtual void Slot68(); virtual void Slot69(); virtual void Slot70(); virtual void Slot71();
    virtual void Slot72(); virtual void Slot73();
    virtual void Copy(unsigned long long nSource, unsigned long long nDest, unsigned int nFlags);   // slot 74 (+0x250)
};

struct Inner_1409BDB60
{
    char _unk0x00[0x20];
    void* pPending;                         // 0x20
    char _unk0x28[0x10];
    void* pTracker;                         // 0x38
    char _unk0x40[0x20];
    CommandList_1409BDB60* pCommandList;    // 0x60

    void CopyBuffer(CopyArgs_1409BDB60* pArgs);
};

// Flushes the owner when something is pending, records the copy between the two buffers and tracks both resources.
// 0x00000001409BDB60
void Inner_1409BDB60::CopyBuffer(CopyArgs_1409BDB60* pArgs)
{
    Buffer_1409BDB60* pSource = pArgs->pSource;
    Buffer_1409BDB60* pDest = pArgs->pDest;
    if (pPending)
        sub_00000001409C4B20((char*)this - 0x20);
    pCommandList->Copy(pSource->nAddress + pArgs->nSourceOffset, pDest->nAddress + pArgs->nDestOffset, pArgs->nFlags);
    Resource_1409BC690* pSourceResource = pSource->pResource;
    if (pSourceResource && pSourceResource->pData)
        sub_00000001409ABE20(pTracker, pSourceResource);
    Resource_1409BC690* pDestResource = pDest->pResource;
    if (pDestResource && pDestResource->pData)
        sub_00000001409ABE20(pTracker, pDestResource);
}
