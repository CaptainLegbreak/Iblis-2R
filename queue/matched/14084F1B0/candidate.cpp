// Copies the pointer at +0x08 to a local and passes the local's address to sub_00000001408140F0; the dead
// parameter's home slot holds the local.

struct sub_000000014084F1B0_Object
{
    char unk0x00[0x8];
    sub_000000014084F1B0_Object* pNext;   // +0x08
};

void sub_00000001408140F0(sub_000000014084F1B0_Object** ppObject);   // 0x00000001408140F0

// 0x000000014084F1B0
void sub_000000014084F1B0(sub_000000014084F1B0_Object* pObject)
{
    sub_000000014084F1B0_Object* pNext = pObject->pNext;
    sub_00000001408140F0(&pNext);
}
