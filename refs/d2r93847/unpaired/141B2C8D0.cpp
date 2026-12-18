// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x141B2E230). Written from the disassembly.

struct sub_0000000141B2C8D0_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_0000000141B2E230(sub_0000000141B2C8D0_Object* pObject, const sub_0000000141B2C8D0_Object* pOther);   // 0x0000000141B2E230

// 0x0000000141B2C8D0
void sub_0000000141B2C8D0(sub_0000000141B2C8D0_Object* pObject, const sub_0000000141B2C8D0_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_0000000141B2E230(pObject, pOther);
    }
}
