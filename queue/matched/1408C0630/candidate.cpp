// Copies the pointer at +0x08 to a local and passes the local's address to sub_0000000140885970; the dead
// parameter's home slot holds the local.

struct sub_00000001408C0630_Object
{
    char unk0x00[0x8];
    sub_00000001408C0630_Object* pNext;   // +0x08
};

void sub_0000000140885970(sub_00000001408C0630_Object** ppObject);   // 0x0000000140885970

// 0x00000001408C0630
void sub_00000001408C0630(sub_00000001408C0630_Object* pObject)
{
    sub_00000001408C0630_Object* pNext = pObject->pNext;
    sub_0000000140885970(&pNext);
}
