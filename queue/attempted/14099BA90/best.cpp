extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

void sub_0000000140980790(void* pList, void* pItem, char nFlags);   // 0x0000000140980790
// iblis: differs the third argument is a state code (9 here), which a bool parameter would turn into 1

struct CommandList_14099BA90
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
    virtual void Slot72(); virtual void Slot73(); virtual void Slot74(); virtual void Slot75();
    virtual void Slot76(); virtual void Slot77(); virtual void Slot78(); virtual void Slot79();
    virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83();
    virtual void Slot84(); virtual void Slot85(); virtual void Slot86(); virtual void Slot87();
    virtual void Slot88();
    virtual void Flush(int nFlags);         // 0x2C8
};

struct Device_14099BA90
{
    char pad00[0x20];
    CommandList_14099BA90 tList;            // 0x20
};

struct Recorder_14099BA90
{
    void* p00;
    Device_14099BA90* pDevice;              // 0x08
};

struct Context_14099BA90
{
    Recorder_14099BA90* pRecorder;          // 0x00
};

struct Resource_14099BA90
{
    void* p00;
    void* pHandle;                          // 0x08
};

struct Targets_14099BA90
{
    char pad00[0x28];
    Resource_14099BA90* pColor;             // 0x28
    Resource_14099BA90* pDepth;             // 0x30
};

// One barrier of a batch.
struct Barrier_14099BA90
{
    void* pResource;                        // 0x00
    char pad08[0x8];
    unsigned char nState : 8;               // 0x10
    unsigned char nFlags : 8;               // 0x11
    char pad12[0x20 - 0x12];
    void* p20;                              // 0x20
    unsigned char nState2 : 8;              // 0x28
    unsigned char nFlags2 : 8;              // 0x29
    char pad2A[0x30 - 0x2A];
};

struct Batch_14099BA90
{
    unsigned int nCount;                    // 0x000
    char pad004[0x10 - 0x4];
    Barrier_14099BA90* pSpecialUsed;        // 0x010
    char pad018[0x30 - 0x18];
    Barrier_14099BA90 aBarriers[8];         // 0x030
    Barrier_14099BA90 tSpecial;             // 0x1B0

    void AddTransition(void* pResource)
    {
        Barrier_14099BA90& tBarrier = aBarriers[nCount++];
        tBarrier.pResource = pResource;
        tBarrier.nState = 2;
        memset(&tBarrier.p20, 0, 0x10);
        tBarrier.nFlags = tBarrier.nFlags != 2 ? 1 : 3;
    }
    void SetSpecialBefore(void* pResource)
    {
        Barrier_14099BA90& tBarrier = Special();
        tBarrier.pResource = pResource;
        tBarrier.nState = 1;
        tBarrier.nFlags = tBarrier.nFlags != 2 ? 1 : 3;
    }
    void SetSpecialAfter(void* pResource)
    {
        Barrier_14099BA90& tBarrier = Special();
        tBarrier.pResource = pResource;
        tBarrier.nState2 = 1;
        tBarrier.nFlags2 = tBarrier.nFlags2 != 2 ? 1 : 3;
    }
    Barrier_14099BA90& Special()
    {
        if (!pSpecialUsed)
            pSpecialUsed = &tSpecial;
        return tSpecial;
    }
};

struct Pass_14099BA90
{
    void* p00;
    Targets_14099BA90* pTargets;            // 0x08
};

// Records the color target, queues its transition and the depth target's two, then flushes the command list.
// 0x000000014099BA90
void sub_000000014099BA90(Pass_14099BA90* pThis, Context_14099BA90* pContext, Batch_14099BA90* pBatch)
{
    sub_0000000140980790(pThis->pTargets->pColor, pContext, 9);
    pBatch->AddTransition(pThis->pTargets->pColor->pHandle);
    pBatch->SetSpecialBefore(pThis->pTargets->pDepth->pHandle);
    pBatch->SetSpecialAfter(pThis->pTargets->pDepth->pHandle);
    pContext->pRecorder->pDevice->tList.Flush(0);
}
