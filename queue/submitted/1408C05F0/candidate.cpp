// Copies the pointer at +0x08 to a local and passes the local's address to sub_00000001408863C0; the dead
// parameter's home slot holds the local.

struct sub_00000001408C05F0_Object
{
    char unk0x00[0x8];
    sub_00000001408C05F0_Object* pNext;   // +0x08
};

void sub_00000001408863C0(sub_00000001408C05F0_Object** ppObject);   // 0x00000001408863C0

// 0x00000001408C05F0
void sub_00000001408C05F0(sub_00000001408C05F0_Object* pObject)
{
    sub_00000001408C05F0_Object* pNext = pObject->pNext;
    sub_00000001408863C0(&pNext);
}
