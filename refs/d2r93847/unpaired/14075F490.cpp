// Stores the int in the slot 0x14078BDB0 returns for the member at +0x17F0.

struct sub_000000014075F490_Object
{
    char _unk0x0000[0x17F0];
    char tMember;                                    // +0x17F0
};

int* sub_000000014078BDB0(void* pMember);   // 0x000000014078BDB0

// 0x000000014075F490
void sub_000000014075F490(sub_000000014075F490_Object* pObject, int nValue)
{
    *sub_000000014078BDB0(&pObject->tMember) = nValue;
}
