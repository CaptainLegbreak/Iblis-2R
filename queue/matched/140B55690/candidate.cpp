// Passes the pointer at +0x00 and the object itself to sub_0000000140B556A0.

struct sub_0000000140B55690_Object
{
    void* pOwner;                   // +0x00
};

void sub_0000000140B556A0(void* pOwner, sub_0000000140B55690_Object* pObject);   // 0x0000000140B556A0

// 0x0000000140B55690
void sub_0000000140B55690(sub_0000000140B55690_Object* pObject)
{
    return sub_0000000140B556A0(pObject->pOwner, pObject);
}
