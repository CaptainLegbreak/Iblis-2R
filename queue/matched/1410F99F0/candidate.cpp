struct Obj_1410F99F0 { void* vtbl; void* pTarget; };

struct Owner_1410F8BA0;
struct Message_141175800;
struct Payload_1413832F0;
void sub_00000001410F8BA0(Owner_1410F8BA0* pOwner, const Message_141175800& tAccount, const Payload_1413832F0& tCallback);   // 0x00000001410F8BA0

// 0x00000001410F99F0
void sub_00000001410F99F0(Obj_1410F99F0* pThis)
{
    sub_00000001410F8BA0((Owner_1410F8BA0*)pThis->pTarget, *(const Message_141175800*)((char*)pThis + 0x10), *(const Payload_1413832F0*)((char*)pThis + 0x30));
}
