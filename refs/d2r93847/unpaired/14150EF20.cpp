// D2R-only: whether the owner passes its check and then the argument passes its own. Written from the disassembly.

struct Unk_14150EF20
{
    void* pOwner;   // +0x00
};

bool sub_00000001401BF550(void* pOwner);   // 0x00000001401BF550
bool sub_00000001400E6D80(void* pArg);   // 0x00000001400E6D80

// 0x000000014150EF20
bool sub_000000014150EF20(Unk_14150EF20* pThis, void* pArg)
{
    if (sub_00000001401BF550(pThis->pOwner))
    {
        return sub_00000001400E6D80(pArg);
    }
    return false;
}
