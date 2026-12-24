struct Owner_14090DE10;
struct Target_14090D9E0
{
    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};

// 0x0000000140936D10
void sub_0000000140936D10(char* pThis, char* p2)
{
    ((Target_14090D9E0*)(*(void**)(pThis + 0x28)))->sub_000000014090D9E0((Owner_14090DE10*)(p2 + 0x348));
}
