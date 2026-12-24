struct Resource_1409BC690
{
    int nStatus;                                // 0x00
    void* pUnderlying;                          // 0x08
};
void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20
struct Owner_1409C58A0;
void sub_00000001409C58A0(Owner_1409C58A0* pOwner);   // 0x00000001409C58A0

struct Buffer_1409B9260
{
    int nId;                                    // 0x00
    void* pResource;                            // 0x08
    char pad10[0x60 - 0x10];
    Resource_1409BC690* pManaged;               // 0x60
};
struct ICommandList_1409B9260
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void ExecuteIndirect(void* pSignature, unsigned int nMax, void* pArguments, unsigned long long nOffset, void* pCount, unsigned long long nCountOffset);   // 0x1D8
};
struct Device_1409B9260
{
    char pad00[0xAE0];
    void* pSignature;                           // 0xAE0
};
struct CmdList_1409B9260
{
    char pad00[0x28];
    Device_1409B9260* pDevice;                  // 0x28
    ICommandList_1409B9260* pList;              // 0x30
    char pad38[0x58 - 0x38];
    void* pTracker;                             // 0x58

    void Track(Buffer_1409B9260* pBuffer)
    {
        Resource_1409BC690* pManaged = pBuffer->pManaged;
        if (pManaged && pManaged->pUnderlying)
            sub_00000001409ABE20(pTracker, pManaged);
    }
    void DrawIndirect(Buffer_1409B9260* pArguments, unsigned int nOffset, unsigned int nMax, Buffer_1409B9260* pCount, unsigned int nCountOffset)
    {
        sub_00000001409C58A0((Owner_1409C58A0*)this);
        void* pSignature = pDevice->pSignature;
        pList->ExecuteIndirect(pSignature, nMax, pArguments->pResource, nOffset, pCount ? pCount->pResource : nullptr, nCountOffset);
        Track(pArguments);
        if (pCount)
            Track(pCount);
    }
};

// Runs indirect commands from a buffer, their count from another one when there is one, and keeps both resident.
// 0x00000001409B9260
void sub_00000001409B9260(void* pInterface, Buffer_1409B9260* pArguments, unsigned int nOffset, unsigned int nMax, Buffer_1409B9260* pCount, unsigned int nCountOffset)
{
    CmdList_1409B9260* pThis = (CmdList_1409B9260*)((char*)pInterface - 0x20);
    pThis->DrawIndirect(pArguments, nOffset, nMax, pCount, nCountOffset);
}
