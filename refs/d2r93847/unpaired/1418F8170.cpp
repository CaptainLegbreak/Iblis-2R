// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x1418F8AF0). Written from the disassembly.

struct sub_00000001418F8170_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_00000001418F8AF0(sub_00000001418F8170_Object* pObject, const sub_00000001418F8170_Object* pOther);   // 0x00000001418F8AF0

// 0x00000001418F8170
void sub_00000001418F8170(sub_00000001418F8170_Object* pObject, const sub_00000001418F8170_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_00000001418F8AF0(pObject, pOther);
    }
}
