// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x141B2DA50). Written from the disassembly.

struct sub_0000000141B2C810_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_0000000141B2DA50(sub_0000000141B2C810_Object* pObject, const sub_0000000141B2C810_Object* pOther);   // 0x0000000141B2DA50

// 0x0000000141B2C810
void sub_0000000141B2C810(sub_0000000141B2C810_Object* pObject, const sub_0000000141B2C810_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_0000000141B2DA50(pObject, pOther);
    }
}
