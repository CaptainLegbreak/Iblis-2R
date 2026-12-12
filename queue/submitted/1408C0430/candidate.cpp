// Copies the pointer at +0x08 to a local and passes the local's address to sub_0000000140886600; the dead
// parameter's home slot holds the local.

struct sub_00000001408C0430_Object
{
    char unk0x00[0x8];
    sub_00000001408C0430_Object* pNext;   // +0x08
};

void sub_0000000140886600(sub_00000001408C0430_Object** ppObject);   // 0x0000000140886600

// 0x00000001408C0430
void sub_00000001408C0430(sub_00000001408C0430_Object* pObject)
{
    sub_00000001408C0430_Object* pNext = pObject->pNext;
    sub_0000000140886600(&pNext);
}
