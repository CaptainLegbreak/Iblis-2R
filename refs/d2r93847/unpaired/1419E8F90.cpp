// Runs 0x1419EB990 on the pointer the object keeps at +0x08 and reports success.

struct sub_00000001419E8F90_Object
{
    void* pVTable;                                   // +0x00
    void* pTarget;                                   // +0x08
};

void sub_00000001419EB990(void* pTarget);   // 0x00000001419EB990

// 0x00000001419E8F90
bool sub_00000001419E8F90(sub_00000001419E8F90_Object* pObject)
{
    sub_00000001419EB990(pObject->pTarget);
    return true;
}
