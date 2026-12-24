struct Desc_1405AF9E0 { void* a; void* b; void* c; };
struct Obj_1405AF9E0 { void* p0; Desc_1405AF9E0 tDesc; };
void sub_00000001405A7690(Desc_1405AF9E0* pDesc); // 0x00000001405A7690

// 0x00000001405AF9E0
void sub_00000001405AF9E0(Obj_1405AF9E0* pObj)
{
    Desc_1405AF9E0 tDesc = pObj->tDesc;
    sub_00000001405A7690(&tDesc);
}
