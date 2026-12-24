struct sub_0000000140226610_Info
{
    unsigned char pad0[0x9C];
    bool bEnabled;
};

struct sub_0000000140226610_Target
{
    unsigned char pad0[8];
    int nId;
    unsigned char padC[4];
    sub_0000000140226610_Info* pInfo;
};

struct sub_0000000140226610_Source
{
    unsigned char pad0[8];
    int nId;
};

struct Owner_140226670
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24();
    virtual void Leave(void* pArg);         // 0xC8
    unsigned char pad08[0x610 - 0x08];
    sub_0000000140226610_Target* pTarget;   // 0x610

    void Respond(void* pArg, unsigned char nAnswer);
};

struct Unit;
Unit* sub_00000001402264B0(); // 0x00000001402264B0
void sub_0000000140149590(char nType, int nMode, int nTargetId, int nSourceId, int nArg5, int nArg6, int nArg7); // 0x0000000140149590
int sub_00000001400C34C0(sub_0000000140226610_Target* pTarget);   // 0x00000001400C34C0
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530

// Answers the target's request (0: accept, 3: decline, 0xFF: leave) and plays the target's sound.
// 0x0000000140226670
void Owner_140226670::Respond(void* pArg, unsigned char nAnswer)
{
    sub_0000000140226610_Target* pTarget = this->pTarget;
    sub_0000000140226610_Source* pSource = (sub_0000000140226610_Source*)sub_00000001402264B0();
    if (!pTarget || !pTarget->pInfo->bEnabled)
        return;
    switch (nAnswer)
    {
    case 0:
    {
        int nSourceId = -1;
        if (pSource)
            nSourceId = pSource->nId;
        sub_0000000140149590(0x63, 1, pTarget->nId, nSourceId, 1, 0, 0);
        break;
    }
    case 3:
    {
        int nSourceId = -1;
        if (pSource)
            nSourceId = pSource->nId;
        sub_0000000140149590(0x63, 1, pTarget->nId, nSourceId, 2, 0, 0);
        break;
    }
    case 0xFF:
        Leave(pArg);
        break;
    }
    sub_000000014010F530(sub_00000001400C34C0(pTarget), nullptr, nullptr, nullptr, false);
}
