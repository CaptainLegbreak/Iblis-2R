struct Unit;
struct MonsterText_1401E28E0
{
    char pad000[0x9C];
    bool bTalks;                            // 0x9C
};
struct Npc_1401E28E0
{
    char pad000[0x10];
    MonsterText_1401E28E0* pText;                // 0x10
};
struct Panel_1401E28E0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Close(void* pArg);
    char pad008[0x608 - 0x08];
    Npc_1401E28E0* pNpc;                         // 0x608
};
Unit* sub_00000001401E2730();   // 0x00000001401E2730
void sub_000000014013ED70(const Unit* pNpc, const Unit* pOther, unsigned char nParam);   // 0x000000014013ED70
// iblis: differs the definition takes two units and a byte, as this caller passes them
struct sub_0000000140226610_Target;
int sub_00000001400AC000(sub_0000000140226610_Target* pTarget);   // 0x00000001400AC000
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

// Answers the NPC's offer: 0 and 3 tell the server, 0xFF closes the panel; then the NPC speaks.
// 0x00000001401E28E0
void sub_00000001401E28E0(Panel_1401E28E0* pPanel, void* pArg, unsigned char nAnswer)
{
    Npc_1401E28E0* pNpc = pPanel->pNpc;
    Unit* pUnit = sub_00000001401E2730();
    if (!pNpc || !pNpc->pText->bTalks)
        return;
    switch (nAnswer)
    {
    case 0:
        sub_000000014013ED70(reinterpret_cast<Unit*>(pNpc), pUnit, 1);
        break;
    case 3:
        sub_000000014013ED70(reinterpret_cast<Unit*>(pNpc), pUnit, 2);
        break;
    case 0xFF:
        pPanel->Close(pArg);
        break;
    }
    SOUNDINST_PlaySound(sub_00000001400AC000(reinterpret_cast<sub_0000000140226610_Target*>(pNpc)), nullptr, nullptr, nullptr, false);
}
