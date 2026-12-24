// Runs the owner's first update step, then its common refresh; always succeeds.

struct Owner_140F165A0;
void sub_0000000140F16600(void* pThis, bool bFlag);   // 0x0000000140F16600
// iblis: differs the owner type here is this unit's own name for the same object
void sub_000000014077B820(Owner_140F165A0* pOwner);   // 0x000000014077B820
// iblis: differs the call passes the owner in rcx, as the verified 0x140ED7490 and 0x140ED74D0 declare it

// 0x0000000140F165A0
bool sub_0000000140F165A0(Owner_140F165A0* pOwner)
{
    sub_0000000140F16600(pOwner, true);
    sub_000000014077B820(pOwner);
    return true;
}
