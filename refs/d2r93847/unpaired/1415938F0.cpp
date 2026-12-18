// Runs 0x1415AC390 on the pointer the object keeps at +0xC18 and returns 0.

struct sub_00000001415938F0_Object
{
    char _unk0x000[0xC18];
    void* pTarget;                                   // +0xC18
};

void sub_00000001415AC390(void* pTarget);   // 0x00000001415AC390

// 0x00000001415938F0
int sub_00000001415938F0(sub_00000001415938F0_Object* pObject)
{
    sub_00000001415AC390(pObject->pTarget);
    return 0;
}
