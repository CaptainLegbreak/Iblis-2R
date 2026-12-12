struct First_140DD3360 { char pad[0x38]; };
struct Second_140DD3360 { void* p0; };
struct Slot_140DD3360 { void* pValue; };
struct Obj_140DD3360 : First_140DD3360, Second_140DD3360 { char pad40[0x1F8 - 0x40]; Slot_140DD3360 tSlot; };
void sub_0000000140DECCD0(Obj_140DD3360* pObj, Slot_140DD3360* pSlot); // 0x0000000140DECCD0

// 0x0000000140DD3360
int sub_0000000140DD3360(Second_140DD3360* pBase)
{
    Obj_140DD3360* pObj = static_cast<Obj_140DD3360*>(pBase);
    Slot_140DD3360* pSlot = &pObj->tSlot;
    pSlot->pValue = nullptr;
    sub_0000000140DECCD0(pObj, pSlot);
    return 0;
}
