// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x14135AE90). Written from the disassembly.

struct sub_000000014135AD70_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_000000014135AE90(sub_000000014135AD70_Object* pObject, const sub_000000014135AD70_Object* pOther);   // 0x000000014135AE90

// 0x000000014135AD70
void sub_000000014135AD70(sub_000000014135AD70_Object* pObject, const sub_000000014135AD70_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_000000014135AE90(pObject, pOther);
    }
}
