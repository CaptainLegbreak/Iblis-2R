// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x14183F910). Written from the disassembly.

struct sub_000000014183E160_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_000000014183F910(sub_000000014183E160_Object* pObject, const sub_000000014183E160_Object* pOther);   // 0x000000014183F910

// 0x000000014183E160
void sub_000000014183E160(sub_000000014183E160_Object* pObject, const sub_000000014183E160_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_000000014183F910(pObject, pOther);
    }
}
