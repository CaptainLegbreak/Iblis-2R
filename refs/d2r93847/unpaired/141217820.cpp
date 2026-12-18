// When the id matches +0x10, posts message (3, 4) with zero arguments to 0x141209EA0's target (0x14120A2F0); returns
// 0. Written from the disassembly.

void* sub_0000000141209EA0();   // 0x0000000141209EA0
void sub_000000014120A2F0(void* pTarget, int nMessage, int nKind, int nArg, void* pArg1, void* pArg2);   // 0x000000014120A2F0

struct sub_0000000141217820_Object
{
    char _unk0x00[0x10];
    int nId;                                         // +0x10
};

// 0x0000000141217820
int sub_0000000141217820(sub_0000000141217820_Object* pObject, int nId)
{
    if (nId == pObject->nId)
        sub_000000014120A2F0(sub_0000000141209EA0(), 3, 4, 0, nullptr, nullptr);
    return 0;
}
