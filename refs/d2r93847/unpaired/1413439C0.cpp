// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x141343A70). Written from the disassembly.

struct sub_00000001413439C0_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_0000000141343A70(sub_00000001413439C0_Object* pObject, const sub_00000001413439C0_Object* pOther);   // 0x0000000141343A70

// 0x00000001413439C0
void sub_00000001413439C0(sub_00000001413439C0_Object* pObject, const sub_00000001413439C0_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_0000000141343A70(pObject, pOther);
    }
}
