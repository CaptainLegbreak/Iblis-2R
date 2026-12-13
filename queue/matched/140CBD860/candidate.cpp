// Runs the mode's handler on the owner's sub-object when it is active, notifies the interface, then continues with the next update step.

struct Sub_140CBD860
{
    char aUnk00[0x8A];
    unsigned char nMode;                        // 0x8A
    char aUnk8B[0x90 - 0x8B];
    void* pActive;                              // 0x90
};

struct Interface_140CBD860
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22();
    virtual void Notify();                      // 0xB8
};

struct Owner_140CBD860
{
    char aUnk000[0x1A8];
    Interface_140CBD860* pInterface;            // 0x1A8
    char aUnk1B0[0x208 - 0x1B0];
    Sub_140CBD860 tSub;                         // 0x208
};

void sub_0000000140D18D70(Sub_140CBD860* pSub);   // 0x0000000140D18D70
void sub_0000000140D18460(Sub_140CBD860* pSub);   // 0x0000000140D18460
void sub_0000000140D189C0(Sub_140CBD860* pSub);   // 0x0000000140D189C0
void sub_0000000140CBD8C0(Owner_140CBD860* pOwner);   // 0x0000000140CBD8C0

// 0x0000000140CBD860
void sub_0000000140CBD860(Owner_140CBD860* pOwner)
{
    Sub_140CBD860* pSub = &pOwner->tSub;
    if (pSub->pActive)
    {
        switch (pSub->nMode)
        {
        case 0:
            sub_0000000140D18D70(pSub);
            break;
        case 1:
            sub_0000000140D18460(pSub);
            break;
        case 2:
            sub_0000000140D189C0(pSub);
            break;
        }
    }
    pOwner->pInterface->Notify();
    sub_0000000140CBD8C0(pOwner);
}
