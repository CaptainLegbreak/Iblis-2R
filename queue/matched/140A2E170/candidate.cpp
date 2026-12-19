void sub_0000000140A37810(char* pOuter);   // 0x0000000140A37810

struct Region_140A336C0
{
    unsigned char aData[0x10];
};

void* sub_0000000140A36900(unsigned char nType, void* pArg, Region_140A336C0* pRegion);   // 0x0000000140A36900

struct Resource_140A2F2A0
{
    void* pVtable;
    void* pData;                            // 0x08
};

void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

struct Device_140A2E170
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
    virtual void Slot48();
    virtual void Slot49();
    virtual void Update(void* pTarget, void* pSecond, void* pFirst, void* pData, int nFlags, void* pExtra);   // slot 50 (+0x190)
};

struct Desc_140A2E170
{
    char _unk0x00[8];
    void* pFirst;                          // 0x08
    void* pSecond;                         // 0x10
    char _unk0x18[8];
    void* pTarget;                         // 0x20
    char _unk0x28[8];
    unsigned char nFormat;                 // 0x30
    char _unk0x31[7];
    Resource_140A2F2A0* pExtra;               // 0x38
};

struct Inner_140A2E170
{
    char _unk0x00[0x10];
    Device_140A2E170* pDevice;             // 0x10
    char _unk0x18[8];
    void* pPending;                        // 0x20
    char _unk0x28[0x10];
    void* pSink;                 // 0x38

    void Upload(Desc_140A2E170* pDesc, void* pSource);
};

// Flushes the owner when something is pending, converts the source into the descriptor's format and uploads it,
// then hands any extra data to the sink.
// 0x0000000140A2E170
void Inner_140A2E170::Upload(Desc_140A2E170* pDesc, void* pSource)
{
    if (pPending)
        sub_0000000140A37810((char*)this - 0x20);
    Region_140A336C0 tRegion;
    void* pData = sub_0000000140A36900(pDesc->nFormat, pSource, &tRegion);
    pDevice->Update(pDesc->pTarget, pDesc->pSecond, pDesc->pFirst, pData, 0, nullptr);
    Resource_140A2F2A0* pExtra = pDesc->pExtra;
    if (pExtra && pExtra->pData)
        sub_0000000140A1EA30(pSink, pExtra);
}
