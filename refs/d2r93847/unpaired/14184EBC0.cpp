// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x14184F2C0). Written from the disassembly.

struct sub_000000014184EBC0_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_000000014184F2C0(sub_000000014184EBC0_Object* pObject, const sub_000000014184EBC0_Object* pOther);   // 0x000000014184F2C0

// 0x000000014184EBC0
void sub_000000014184EBC0(sub_000000014184EBC0_Object* pObject, const sub_000000014184EBC0_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_000000014184F2C0(pObject, pOther);
    }
}
