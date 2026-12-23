struct Obj_1410F9B60 { void* vtbl; void* pTarget; };

struct Owner_1410F8900;
struct Message_141175800;
struct Payload_1413832F0;
void sub_00000001410F8900(Owner_1410F8900* pOwner, const Message_141175800& tAccount, const Payload_1413832F0& tCallback);   // 0x00000001410F8900

// 0x00000001410F9B60
void sub_00000001410F9B60(Obj_1410F9B60* pThis)
{
    sub_00000001410F8900((Owner_1410F8900*)pThis->pTarget, *(const Message_141175800*)((char*)pThis + 0x10), *(const Payload_1413832F0*)((char*)pThis + 0x30));
}
