// Calls sub_00000001403DCF10 when the second argument is set and its type at +0x00 is 3.

struct sub_00000001403DCFD0_Object
{
    int nType;                      // +0x00
};

void sub_00000001403DCF10(void* pOwner, sub_00000001403DCFD0_Object* pObject);   // 0x00000001403DCF10

// 0x00000001403DCFD0
void sub_00000001403DCFD0(void* pOwner, sub_00000001403DCFD0_Object* pObject)
{
    if (pObject && pObject->nType == 3)
    {
        sub_00000001403DCF10(pOwner, pObject);
    }
}
