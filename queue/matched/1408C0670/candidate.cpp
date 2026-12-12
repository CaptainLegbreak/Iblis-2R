// Copies the pointer at +0x08 to a local and passes the local's address to sub_00000001408856C0; the dead
// parameter's home slot holds the local.

struct sub_00000001408C0670_Object
{
    char unk0x00[0x8];
    sub_00000001408C0670_Object* pNext;   // +0x08
};

void sub_00000001408856C0(sub_00000001408C0670_Object** ppObject);   // 0x00000001408856C0

// 0x00000001408C0670
void sub_00000001408C0670(sub_00000001408C0670_Object* pObject)
{
    sub_00000001408C0670_Object* pNext = pObject->pNext;
    sub_00000001408856C0(&pNext);
}
