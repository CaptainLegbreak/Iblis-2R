// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x14189DBB0). Written from the disassembly.

struct sub_000000014189DA50_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_000000014189DBB0(sub_000000014189DA50_Object* pObject, const sub_000000014189DA50_Object* pOther);   // 0x000000014189DBB0

// 0x000000014189DA50
void sub_000000014189DA50(sub_000000014189DA50_Object* pObject, const sub_000000014189DA50_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_000000014189DBB0(pObject, pOther);
    }
}
