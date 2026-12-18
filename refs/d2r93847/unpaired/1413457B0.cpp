// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x1413458D0). Written from the disassembly.

struct sub_00000001413457B0_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_00000001413458D0(sub_00000001413457B0_Object* pObject, const sub_00000001413457B0_Object* pOther);   // 0x00000001413458D0

// 0x00000001413457B0
void sub_00000001413457B0(sub_00000001413457B0_Object* pObject, const sub_00000001413457B0_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_00000001413458D0(pObject, pOther);
    }
}
