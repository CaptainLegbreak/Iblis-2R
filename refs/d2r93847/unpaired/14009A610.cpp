// D2R-only (CUnit.cpp): returns a copy of the 12-byte value the game computes. Written from the disassembly.

struct Unk_14009A610_Value
{
    int nX;   // +0x00
    int nY;   // +0x04
    int nZ;   // +0x08
};

Unk_14009A610_Value sub_000000014008AE70();   // 0x000000014008AE70

// 0x000000014009A610
Unk_14009A610_Value sub_000000014009A610()
{
    const Unk_14009A610_Value tValue = sub_000000014008AE70();
    return tValue;
}
