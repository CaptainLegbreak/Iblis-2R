struct Obj_1410757C0 { void* vtbl; void* pTarget; };

struct Owner_141074560;
struct Message_1410F1350;
struct Payload_1412F4B00;
void sub_0000000141074560(Owner_141074560* pOwner, const Message_1410F1350& tAccount, const Payload_1412F4B00& tCallback);   // 0x0000000141074560

// 0x00000001410757C0
void sub_00000001410757C0(Obj_1410757C0* pThis)
{
    sub_0000000141074560((Owner_141074560*)pThis->pTarget, *(const Message_1410F1350*)((char*)pThis + 0x10), *(const Payload_1412F4B00*)((char*)pThis + 0x30));
}
