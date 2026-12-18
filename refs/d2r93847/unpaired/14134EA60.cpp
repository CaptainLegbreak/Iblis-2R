// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x14134EB80). Written from the disassembly.

struct sub_000000014134EA60_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_000000014134EB80(sub_000000014134EA60_Object* pObject, const sub_000000014134EA60_Object* pOther);   // 0x000000014134EB80

// 0x000000014134EA60
void sub_000000014134EA60(sub_000000014134EA60_Object* pObject, const sub_000000014134EA60_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_000000014134EB80(pObject, pOther);
    }
}
