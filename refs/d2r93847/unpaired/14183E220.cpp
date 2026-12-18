// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x141840EC0). Written from the disassembly.

struct sub_000000014183E220_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_0000000141840EC0(sub_000000014183E220_Object* pObject, const sub_000000014183E220_Object* pOther);   // 0x0000000141840EC0

// 0x000000014183E220
void sub_000000014183E220(sub_000000014183E220_Object* pObject, const sub_000000014183E220_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_0000000141840EC0(pObject, pOther);
    }
}
