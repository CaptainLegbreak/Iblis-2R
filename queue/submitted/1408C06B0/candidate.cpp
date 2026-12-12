// Copies the pointer at +0x08 to a local and passes the local's address to sub_0000000140885490; the dead
// parameter's home slot holds the local.

struct sub_00000001408C06B0_Object
{
    char unk0x00[0x8];
    sub_00000001408C06B0_Object* pNext;   // +0x08
};

void sub_0000000140885490(sub_00000001408C06B0_Object** ppObject);   // 0x0000000140885490

// 0x00000001408C06B0
void sub_00000001408C06B0(sub_00000001408C06B0_Object* pObject)
{
    sub_00000001408C06B0_Object* pNext = pObject->pNext;
    sub_0000000140885490(&pNext);
}
