struct Obj_141075650 { void* vtbl; void* pTarget; };

struct Owner_141074800;
struct Message_1410F1350;
struct Payload_1412F4B00;
void sub_0000000141074800(Owner_141074800* pOwner, const Message_1410F1350& tAccount, const Payload_1412F4B00& tCallback);   // 0x0000000141074800

// 0x0000000141075650
void sub_0000000141075650(Obj_141075650* pThis)
{
    sub_0000000141074800((Owner_141074800*)pThis->pTarget, *(const Message_1410F1350*)((char*)pThis + 0x10), *(const Payload_1412F4B00*)((char*)pThis + 0x30));
}
