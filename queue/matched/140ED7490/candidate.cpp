struct Owner_F5B7C0
{
    char pad0[0xB8];
    char tPartB8[1];
};

void sub_0000000140ED77D0(Owner_F5B7C0* pOwner);   // 0x0000000140ED77D0
void sub_0000000140ED7510(Owner_F5B7C0* pOwner);   // 0x0000000140ED7510
struct CallbackList_140ED7C80
{
    void sub_0000000140ED7C80(void* pArgument);   // 0x0000000140ED7C80
};
void sub_000000014077B820(Owner_F5B7C0* pOwner);   // 0x000000014077B820
// iblis: differs the owner is passed in rcx here (mov rcx, rbx right before the call)

// 0x0000000140ED7490
bool sub_0000000140ED7490(Owner_F5B7C0* pOwner)
{
    sub_0000000140ED77D0(pOwner);
    sub_0000000140ED7510(pOwner);
    ((CallbackList_140ED7C80*)(pOwner->tPartB8))->sub_0000000140ED7C80((void*)pOwner);
    sub_000000014077B820(pOwner);
    return true;
}
