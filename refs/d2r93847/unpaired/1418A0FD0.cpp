// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x1418A1440). Written from the disassembly.

struct sub_00000001418A0FD0_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_00000001418A1440(sub_00000001418A0FD0_Object* pObject, const sub_00000001418A0FD0_Object* pOther);   // 0x00000001418A1440

// 0x00000001418A0FD0
void sub_00000001418A0FD0(sub_00000001418A0FD0_Object* pObject, const sub_00000001418A0FD0_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_00000001418A1440(pObject, pOther);
    }
}
