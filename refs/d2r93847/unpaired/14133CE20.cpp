// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x14133CF40). Written from the disassembly.

struct sub_000000014133CE20_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_000000014133CF40(sub_000000014133CE20_Object* pObject, const sub_000000014133CE20_Object* pOther);   // 0x000000014133CF40

// 0x000000014133CE20
void sub_000000014133CE20(sub_000000014133CE20_Object* pObject, const sub_000000014133CE20_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_000000014133CF40(pObject, pOther);
    }
}
