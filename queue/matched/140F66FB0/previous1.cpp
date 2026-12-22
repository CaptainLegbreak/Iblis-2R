// Builds the object in place: two base steps, its own vtable, and two cleared pointers.
extern void* g_00000001417B0D70[];   // 0x00000001417B0D70

struct sub_0000000140F66FB0_Object
{
    void** pVtbl;        // +0x00
    char unk0x08[0x68];
    void* pFirst;        // +0x70
    void* pSecond;       // +0x78
};

void sub_0000000140F66BD0(sub_0000000140F66FB0_Object* pThis);   // 0x0000000140F66BD0
void sub_0000000140F65B50(sub_0000000140F66FB0_Object* pThis);   // 0x0000000140F65B50

// 0x0000000140F66FB0
sub_0000000140F66FB0_Object* sub_0000000140F66FB0(sub_0000000140F66FB0_Object* pThis)
{
    if (pThis)
    {
        sub_0000000140F66BD0(pThis);
        sub_0000000140F65B50(pThis);
        pThis->pVtbl = g_00000001417B0D70;
        pThis->pFirst = nullptr;
        pThis->pSecond = nullptr;
        return pThis;
    }
    return nullptr;
}
