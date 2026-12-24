struct First_140D4F090 { char pad[0x38]; };
struct Second_140D4F090 { void* p0; };
struct Slot_140D4F090 { void* pValue; };
struct Obj_140D4F090 : First_140D4F090, Second_140D4F090 { char pad40[0x1F8 - 0x40]; Slot_140D4F090 tSlot; };
void sub_0000000140D68A00(Obj_140D4F090* pObj, Slot_140D4F090* pSlot); // 0x0000000140D68A00

// 0x0000000140D4F090
int sub_0000000140D4F090(Second_140D4F090* pBase)
{
    Obj_140D4F090* pObj = static_cast<Obj_140D4F090*>(pBase);
    Slot_140D4F090* pSlot = &pObj->tSlot;
    pSlot->pValue = nullptr;
    sub_0000000140D68A00(pObj, pSlot);
    return 0;
}
