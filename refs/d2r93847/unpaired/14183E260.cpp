// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x1418416D0). Written from the disassembly.

struct sub_000000014183E260_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_00000001418416D0(sub_000000014183E260_Object* pObject, const sub_000000014183E260_Object* pOther);   // 0x00000001418416D0

// 0x000000014183E260
void sub_000000014183E260(sub_000000014183E260_Object* pObject, const sub_000000014183E260_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_00000001418416D0(pObject, pOther);
    }
}
