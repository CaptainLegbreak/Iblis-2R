// Runs the owner's first update step, then its common refresh; always succeeds.

struct Owner_140F9A8D0;
void sub_0000000140F9A930(void* pThis, bool bFlag);   // 0x0000000140F9A930
// iblis: differs the owner type here is this unit's own name for the same object
void sub_00000001407EC940(Owner_140F9A8D0* pOwner);   // 0x00000001407EC940
// iblis: differs the call passes the owner in rcx, as the verified 0x140F5B7C0 and 0x140F5B800 declare it

// 0x0000000140F9A8D0
bool sub_0000000140F9A8D0(Owner_140F9A8D0* pOwner)
{
    sub_0000000140F9A930(pOwner, true);
    sub_00000001407EC940(pOwner);
    return true;
}
