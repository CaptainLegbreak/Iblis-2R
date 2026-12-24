// Runs the owner's first update step, then its common refresh; always succeeds.

struct Owner_140F16580;
bool sub_0000000140F16B80(void* pThis, bool bFlag);   // 0x0000000140F16B80
void sub_000000014077B820(Owner_140F16580* pOwner);   // 0x000000014077B820
// iblis: differs the call passes the owner in rcx, as the verified 0x140ED7490 and 0x140ED74D0 declare it

// 0x0000000140F16580
bool sub_0000000140F16580(Owner_140F16580* pOwner)
{
    sub_0000000140F16B80(pOwner, true);
    sub_000000014077B820(pOwner);
    return true;
}
