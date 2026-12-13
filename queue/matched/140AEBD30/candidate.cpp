// Drops one reference and destroys the object when none are left.

struct sub_0000000140AEBD30_Object
{
    int nRefCount;                  // +0x00
};

void sub_0000000140AEBCC0(sub_0000000140AEBD30_Object* pObject);   // 0x0000000140AEBCC0

// 0x0000000140AEBD30
void sub_0000000140AEBD30(sub_0000000140AEBD30_Object* pObject)
{
    if (--pObject->nRefCount == 0)
    {
        sub_0000000140AEBCC0(pObject);
    }
}
