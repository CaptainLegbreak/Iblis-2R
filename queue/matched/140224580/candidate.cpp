// Calls the object's virtual slot 0xE8 / 8 = 29, then clears the byte flag at +0x632.
struct Obj140224580
{
    void** pVtable;
};

// 0x0000000140224580
void sub_0000000140224580(Obj140224580* pThis)
{
    typedef void (*Fn)(Obj140224580*);
    ((Fn)pThis->pVtable[0xe8 / 8])(pThis);
    *((char*)pThis + 0x632) = 0;
}
