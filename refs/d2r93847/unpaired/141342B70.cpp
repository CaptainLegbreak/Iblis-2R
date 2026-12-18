// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x141342C20). Written from the disassembly.

struct sub_0000000141342B70_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_0000000141342C20(sub_0000000141342B70_Object* pObject, const sub_0000000141342B70_Object* pOther);   // 0x0000000141342C20

// 0x0000000141342B70
void sub_0000000141342B70(sub_0000000141342B70_Object* pObject, const sub_0000000141342B70_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_0000000141342C20(pObject, pOther);
    }
}
