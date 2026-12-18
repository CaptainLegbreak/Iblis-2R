// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x141361200). Written from the disassembly.

struct sub_0000000141361150_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_0000000141361200(sub_0000000141361150_Object* pObject, const sub_0000000141361150_Object* pOther);   // 0x0000000141361200

// 0x0000000141361150
void sub_0000000141361150(sub_0000000141361150_Object* pObject, const sub_0000000141361150_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_0000000141361200(pObject, pOther);
    }
}
