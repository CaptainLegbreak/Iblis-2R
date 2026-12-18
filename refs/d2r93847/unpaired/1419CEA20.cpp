// Runs 0x1419CEF00 on the pointer the object keeps at +0x08 and reports success.

struct sub_00000001419CEA20_Object
{
    void* pVTable;                                   // +0x00
    void* pTarget;                                   // +0x08
};

void sub_00000001419CEF00(void* pTarget);   // 0x00000001419CEF00

// 0x00000001419CEA20
bool sub_00000001419CEA20(sub_00000001419CEA20_Object* pObject)
{
    sub_00000001419CEF00(pObject->pTarget);
    return true;
}
