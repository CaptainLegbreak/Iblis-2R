// Runs the owner's pending step when one is queued, forwards the request to the renderer's slot-47 virtual,
// and hands the request's attachment to 0x1409ABE20 when it holds data.
struct Resource_1409BC690 { void* unk0x00; void* pData; };
struct Request_1409BE8D0 { void* unk0x00; void* pHandle; unsigned char pad10[0x20]; Resource_1409BC690* pAttachment; };

struct Renderer_1409BE8D0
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
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46();
    virtual void Submit(void* pHandle, int nFlag, float fValue, bool bFlag2, int nZero, void* pZero);
};

void sub_00000001409C4B20(char* pOwner);   // 0x00000001409C4B20
void sub_00000001409ABE20(void* pTarget, Resource_1409BC690* pAttachment);   // 0x00000001409ABE20

struct Part_1409BE8D0
{
    void* unk0x00;
    void* unk0x08;
    Renderer_1409BE8D0* pRenderer; // 0x10
    void* unk0x18;
    void* pPending;                // 0x20
    void* unk0x28;
    void* unk0x30;
    void* pTarget;                 // 0x38
};

// 0x00000001409BE8D0
void sub_00000001409BE8D0(Part_1409BE8D0* pPart, Request_1409BE8D0* pRequest, bool bFlag, float fValue, bool bFlag2)
{
    if (pPart->pPending)
        sub_00000001409C4B20((char*)pPart - 0x20);
    pPart->pRenderer->Submit(pRequest->pHandle, bFlag, fValue, bFlag2, 0, 0);
    Resource_1409BC690* pAttachment = pRequest->pAttachment;
    if (pAttachment && pAttachment->pData)
        sub_00000001409ABE20(pPart->pTarget, pAttachment);
}
