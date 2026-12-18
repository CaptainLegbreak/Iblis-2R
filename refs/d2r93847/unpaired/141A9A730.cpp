// Assignment: unless the source is the object itself, clears the object (its virtual at +0x18) and copies the
// source in (0x141A9D150). Written from the disassembly.

struct sub_0000000141A9A730_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02();
    virtual void Clear();
};

void sub_0000000141A9D150(sub_0000000141A9A730_Object* pObject, const sub_0000000141A9A730_Object* pOther);   // 0x0000000141A9D150

// 0x0000000141A9A730
void sub_0000000141A9A730(sub_0000000141A9A730_Object* pObject, const sub_0000000141A9A730_Object* pOther)
{
    if (pOther != pObject)
    {
        pObject->Clear();
        sub_0000000141A9D150(pObject, pOther);
    }
}
