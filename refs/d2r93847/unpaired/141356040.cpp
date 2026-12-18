// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x1413560F0). Written from the disassembly.

struct sub_0000000141356040_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_00000001413560F0(sub_0000000141356040_Object* pObject, const sub_0000000141356040_Object* pOther);   // 0x00000001413560F0

// 0x0000000141356040
void sub_0000000141356040(sub_0000000141356040_Object* pObject, const sub_0000000141356040_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_00000001413560F0(pObject, pOther);
    }
}
