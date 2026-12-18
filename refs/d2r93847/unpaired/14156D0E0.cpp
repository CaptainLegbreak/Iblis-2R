// D2R-only: a widget's teardown: resets, runs the member at +0x558's virtual at +0x38, then the widget base's.
// Written from the disassembly.

struct Unk_14156D0E0_Member
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06();
    virtual void V07();   // +0x38
};

struct Unk_14156D0E0
{
    char _unk0x000[0x558];
    Unk_14156D0E0_Member tMember;                    // +0x558
};

void sub_000000014156EBB0(Unk_14156D0E0* pThis, int nValue);   // 0x000000014156EBB0
void sub_00000001408569A0(void* pObject);   // 0x00000001408569A0

// 0x000000014156D0E0
void sub_000000014156D0E0(Unk_14156D0E0* pThis)
{
    sub_000000014156EBB0(pThis, 0);
    pThis->tMember.V07();
    sub_00000001408569A0(pThis);
}
