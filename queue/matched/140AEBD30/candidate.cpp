// Drops one reference and destroys the object when none are left.

struct Object_140AEBCC0
{
    int nRefCount;                  // +0x00
};

Object_140AEBCC0* sub_0000000140AEBCC0(Object_140AEBCC0* pThis);   // 0x0000000140AEBCC0

// 0x0000000140AEBD30
void sub_0000000140AEBD30(Object_140AEBCC0* pObject)
{
    if (--pObject->nRefCount == 0)
    {
        sub_0000000140AEBCC0(pObject);
    }
}
