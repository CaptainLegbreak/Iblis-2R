void sub_0000000140980790(void* pList, void* pItem, char nFlags);   // 0x0000000140980790
// iblis: differs the third argument is a state code (9 here), which a bool parameter would turn into 1

// The command list interface as this caller uses it: slot 42 records a transition of one resource.
struct CommandList_14098F2C0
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
    virtual void Slot40(); virtual void Slot41();
    virtual void Transition(void* pResource, unsigned char nState, bool bFlag, unsigned int nSubresource);   // 0x150
};

struct Device_14098F2C0
{
    char pad00[0x20];
    CommandList_14098F2C0 tList;            // 0x20
};

struct Recorder_14098F2C0
{
    void* p00;
    Device_14098F2C0* pDevice;              // 0x08
};

struct Context_14098F2C0
{
    Recorder_14098F2C0* pRecorder;          // 0x00
};

struct ResourceRef_14098F2C0
{
    void* pResource;                        // 0x00
};

struct Limits_14098F2C0
{
    char pad00[0x10C];
    unsigned int nCount;                    // 0x10C
};

struct Target_14098F2C0
{
    char pad000[0x3F0];
    ResourceRef_14098F2C0* pOptional;       // 0x3F0
    ResourceRef_14098F2C0* pSecond;         // 0x3F8
    ResourceRef_14098F2C0* pFirst;          // 0x400
    char* pSlots;                           // 0x408   0xB0-byte slots
};

struct Pass_14098F2C0
{
    void* p00;
    unsigned int nFrom;                     // 0x08
    unsigned int nTo;                       // 0x0C
    Limits_14098F2C0* pLimits;              // 0x10
    Target_14098F2C0* pTarget;              // 0x18
};

// Moves the pass's three resources (the third when present) for slot nTo, then records slots nFrom and nTo.
// 0x000000014098F2C0
void sub_000000014098F2C0(Pass_14098F2C0* pThis, Context_14098F2C0* pContext)
{
    if (pThis->nTo < pThis->pLimits->nCount)
    {
        pContext->pRecorder->pDevice->tList.Transition(pThis->pTarget->pFirst->pResource, 9, true, pThis->nTo);
        pContext->pRecorder->pDevice->tList.Transition(pThis->pTarget->pSecond->pResource, 9, true, pThis->nTo);
        if (pThis->pTarget->pOptional)
            pContext->pRecorder->pDevice->tList.Transition(pThis->pTarget->pOptional->pResource, 9, true, pThis->nTo);
        sub_0000000140980790(pThis->pTarget->pSlots + pThis->nFrom * 0xB0ull, pContext, 9);
        sub_0000000140980790(pThis->pTarget->pSlots + pThis->nTo * 0xB0ull, pContext, 9);
    }
}
