// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x14134D3E0). Written from the disassembly.

struct sub_000000014134D330_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_000000014134D3E0(sub_000000014134D330_Object* pObject, const sub_000000014134D330_Object* pOther);   // 0x000000014134D3E0

// 0x000000014134D330
void sub_000000014134D330(sub_000000014134D330_Object* pObject, const sub_000000014134D330_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_000000014134D3E0(pObject, pOther);
    }
}
