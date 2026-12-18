// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x141BA4BC0). Written from the disassembly.

struct sub_0000000141BA4B10_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_0000000141BA4BC0(sub_0000000141BA4B10_Object* pObject, const sub_0000000141BA4B10_Object* pOther);   // 0x0000000141BA4BC0

// 0x0000000141BA4B10
void sub_0000000141BA4B10(sub_0000000141BA4B10_Object* pObject, const sub_0000000141BA4B10_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_0000000141BA4BC0(pObject, pOther);
    }
}
