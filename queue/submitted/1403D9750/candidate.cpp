// Calls sub_00000001403D9690 when the second argument is set and its type at +0x00 is 3.

struct sub_00000001403D9750_Object
{
    int nType;                      // +0x00
};

void sub_00000001403D9690(void* pOwner, sub_00000001403D9750_Object* pObject);   // 0x00000001403D9690

// 0x00000001403D9750
void sub_00000001403D9750(void* pOwner, sub_00000001403D9750_Object* pObject)
{
    if (pObject && pObject->nType == 3)
    {
        sub_00000001403D9690(pOwner, pObject);
    }
}
