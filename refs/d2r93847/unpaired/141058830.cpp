// Runs 0x1410586B0 with true on the object kept at +0x10 and returns 0.

struct sub_0000000141058830_Object
{
    char _unk0x00[0x10];
    void* pTarget;                                   // +0x10
};

void sub_00000001410586B0(void* pTarget, bool bFlag);   // 0x00000001410586B0

// 0x0000000141058830
int sub_0000000141058830(sub_0000000141058830_Object* pObject)
{
    sub_00000001410586B0(pObject->pTarget, true);
    return 0;
}
