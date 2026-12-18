// D2R-only: a constructor: sets the vtable and the kind (2), then initialises the rest. Written from the disassembly.

extern const void* const g_0000000141D1BBB0;   // 0x0000000141D1BBB0

struct Unk_1410FFF10
{
    const void* pVtable;   // +0x00
    short nKind;           // +0x08

    Unk_1410FFF10();
};

void sub_0000000141102390(Unk_1410FFF10* pThis);   // 0x0000000141102390

// 0x00000001410FFF10
Unk_1410FFF10::Unk_1410FFF10()
{
    pVtable = &g_0000000141D1BBB0;
    nKind = 2;
    sub_0000000141102390(this);
}
