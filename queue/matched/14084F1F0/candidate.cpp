// Copies the pointer at +0x08 to a local and passes the local's address to sub_0000000140813E70; the dead
// parameter's home slot holds the local.

struct sub_000000014084F1F0_Object
{
    char unk0x00[0x8];
    sub_000000014084F1F0_Object* pNext;   // +0x08
};

void sub_0000000140813E70(sub_000000014084F1F0_Object** ppObject);   // 0x0000000140813E70

// 0x000000014084F1F0
void sub_000000014084F1F0(sub_000000014084F1F0_Object* pObject)
{
    sub_000000014084F1F0_Object* pNext = pObject->pNext;
    sub_0000000140813E70(&pNext);
}
