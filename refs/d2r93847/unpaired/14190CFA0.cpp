// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x14190D270). Written from the disassembly.

struct sub_000000014190CFA0_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_000000014190D270(sub_000000014190CFA0_Object* pObject, const sub_000000014190CFA0_Object* pOther);   // 0x000000014190D270

// 0x000000014190CFA0
void sub_000000014190CFA0(sub_000000014190CFA0_Object* pObject, const sub_000000014190CFA0_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_000000014190D270(pObject, pOther);
    }
}
