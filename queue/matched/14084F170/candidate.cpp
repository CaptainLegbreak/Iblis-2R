// Copies the pointer at +0x08 to a local and passes the local's address to sub_0000000140814320; the dead
// parameter's home slot holds the local.

struct sub_000000014084F170_Object
{
    char unk0x00[0x8];
    sub_000000014084F170_Object* pNext;   // +0x08
};

void sub_0000000140814320(sub_000000014084F170_Object** ppObject);   // 0x0000000140814320

// 0x000000014084F170
void sub_000000014084F170(sub_000000014084F170_Object* pObject)
{
    sub_000000014084F170_Object* pNext = pObject->pNext;
    sub_0000000140814320(&pNext);
}
