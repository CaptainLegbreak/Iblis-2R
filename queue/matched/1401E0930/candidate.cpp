// Calls the object's virtual slot 0xE8 / 8 = 29, then clears the byte flag at +0x632.
struct Obj1401E0930
{
    void** pVtable;
};

// 0x00000001401E0930
void sub_00000001401E0930(Obj1401E0930* pThis)
{
    typedef void (*Fn)(Obj1401E0930*);
    ((Fn)pThis->pVtable[0xe8 / 8])(pThis);
    *((char*)pThis + 0x632) = 0;
}
