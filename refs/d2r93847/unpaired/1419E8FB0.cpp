// Runs 0x1419E45D0 on the pointer the object keeps at +0x08 and reports success.

struct sub_00000001419E8FB0_Object
{
    void* pVTable;                                   // +0x00
    void* pTarget;                                   // +0x08
};

void sub_00000001419E45D0(void* pTarget);   // 0x00000001419E45D0

// 0x00000001419E8FB0
bool sub_00000001419E8FB0(sub_00000001419E8FB0_Object* pObject)
{
    sub_00000001419E45D0(pObject->pTarget);
    return true;
}
