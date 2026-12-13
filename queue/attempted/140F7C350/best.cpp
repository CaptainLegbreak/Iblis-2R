struct Owner_F7C350
{
    char pad0[0x160];
    char tPart160[1];
};

void sub_0000000140F7C180(Owner_F7C350* pOwner, void* pPart);   // 0x0000000140F7C180
bool sub_0000000140F7C4C0(Owner_F7C350* pOwner);   // 0x0000000140F7C4C0
void sub_00000001407EC940(Owner_F7C350* pOwner);   // 0x00000001407EC940

// 0x0000000140F7C350
bool sub_0000000140F7C350(Owner_F7C350* pOwner)
{
    sub_0000000140F7C180(pOwner, pOwner->tPart160);
    if (!sub_0000000140F7C4C0(pOwner))
        return false;
    sub_00000001407EC940(pOwner);
    return true;
}
