// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x141357120). Written from the disassembly.

struct sub_0000000141357070_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_0000000141357120(sub_0000000141357070_Object* pObject, const sub_0000000141357070_Object* pOther);   // 0x0000000141357120

// 0x0000000141357070
void sub_0000000141357070(sub_0000000141357070_Object* pObject, const sub_0000000141357070_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_0000000141357120(pObject, pOther);
    }
}
