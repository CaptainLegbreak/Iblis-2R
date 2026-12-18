// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x14183FAD0). Written from the disassembly.

struct sub_000000014183E1A0_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_000000014183FAD0(sub_000000014183E1A0_Object* pObject, const sub_000000014183E1A0_Object* pOther);   // 0x000000014183FAD0

// 0x000000014183E1A0
void sub_000000014183E1A0(sub_000000014183E1A0_Object* pObject, const sub_000000014183E1A0_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_000000014183FAD0(pObject, pOther);
    }
}
