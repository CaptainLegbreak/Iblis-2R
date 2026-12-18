// Forwards the member at +0x549CB0 of the object to 0x1413B7700 (tail call).

struct sub_000000014139DDD0_Object
{
    char _unk0x000000[0x549CB0];
    char tMember;                                    // +0x549CB0
};

void sub_00000001413B7700(void* pMember);   // 0x00000001413B7700

// 0x000000014139DDD0
void sub_000000014139DDD0(sub_000000014139DDD0_Object* pObject)
{
    sub_00000001413B7700(&pObject->tMember);
}
