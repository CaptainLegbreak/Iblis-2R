// Passes 0x1408CE810's value to 0x1408952B0 for the object at +0xC0 (with true) when there is one. Written from the
// disassembly.

float sub_00000001408CE810(void* pObject);   // 0x00000001408CE810
void sub_00000001408952B0(void* pTarget, float fValue, bool bFlag);   // 0x00000001408952B0

struct sub_00000001408D0540_Object
{
    char _unk0x00[0xC0];
    void* pTarget;                                   // +0xC0
};

// 0x00000001408D0540
void sub_00000001408D0540(sub_00000001408D0540_Object* pObject)
{
    void* pTarget = pObject->pTarget;
    if (pTarget)
    {
        const float fValue = sub_00000001408CE810(pObject);
        sub_00000001408952B0(pTarget, fValue, true);
    }
}
