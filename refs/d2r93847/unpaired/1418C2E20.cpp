// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x1418C3460). Written from the disassembly.

struct sub_00000001418C2E20_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_00000001418C3460(sub_00000001418C2E20_Object* pObject, const sub_00000001418C2E20_Object* pOther);   // 0x00000001418C3460

// 0x00000001418C2E20
void sub_00000001418C2E20(sub_00000001418C2E20_Object* pObject, const sub_00000001418C2E20_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_00000001418C3460(pObject, pOther);
    }
}
