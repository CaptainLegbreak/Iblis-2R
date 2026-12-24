struct Object_14064EC40;
struct Array_140652740;
void sub_0000000140652740(Array_140652740* pArray);   // 0x0000000140652740
struct Widget_1405E8550
{
    ~Widget_1405E8550();   // 0x00000001405E8550
};
void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// Deleting destructor: destroys the list member at 0x290 and the base, then frees the object if asked.
// 0x000000014064EC40
Object_14064EC40* sub_000000014064EC40(Object_14064EC40* pThis, unsigned int nFlags)
{
    sub_0000000140652740(reinterpret_cast<Array_140652740*>(reinterpret_cast<char*>(pThis) + 0x290));
    ((Widget_1405E8550*)pThis)->~Widget_1405E8550();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x4128);
    }
    return pThis;
}
