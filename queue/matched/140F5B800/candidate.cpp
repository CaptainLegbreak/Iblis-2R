struct Owner_F5B800
{
    char pad0[0xB8];
    char tPartB8[1];
};

void sub_0000000140F5BDB0(Owner_F5B800* pOwner);   // 0x0000000140F5BDB0
void sub_0000000140F5B840(Owner_F5B800* pOwner);   // 0x0000000140F5B840
void sub_0000000140F5BFB0(void* pPart, Owner_F5B800* pOwner);   // 0x0000000140F5BFB0
void sub_00000001407EC940(Owner_F5B800* pOwner);   // 0x00000001407EC940
// iblis: differs the owner is passed in rcx here (mov rcx, rbx right before the call)

// 0x0000000140F5B800
bool sub_0000000140F5B800(Owner_F5B800* pOwner)
{
    sub_0000000140F5BDB0(pOwner);
    sub_0000000140F5B840(pOwner);
    sub_0000000140F5BFB0(pOwner->tPartB8, pOwner);
    sub_00000001407EC940(pOwner);
    return true;
}
