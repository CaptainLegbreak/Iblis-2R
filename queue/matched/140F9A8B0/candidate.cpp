// Runs the owner's first update step, then its common refresh; always succeeds.

struct Owner_140F9A8B0;
bool sub_0000000140F9AEB0(void* pThis, bool bFlag);   // 0x0000000140F9AEB0
void sub_00000001407EC940(Owner_140F9A8B0* pOwner);   // 0x00000001407EC940
// iblis: differs the call passes the owner in rcx, as the verified 0x140F5B7C0 and 0x140F5B800 declare it

// 0x0000000140F9A8B0
bool sub_0000000140F9A8B0(Owner_140F9A8B0* pOwner)
{
    sub_0000000140F9AEB0(pOwner, true);
    sub_00000001407EC940(pOwner);
    return true;
}
