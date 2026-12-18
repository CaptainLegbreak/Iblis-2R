// Destructor body: resets the vtable slot from the constant 0x141D68D80, releases the object held at +0x08
// (0x1408208C0) and clears it. Written from the disassembly as a plain function.

struct sub_00000001407EEDC0_Object
{
    const void* pVtable;                             // +0x00
    void* pHeld;                                     // +0x08
};

extern const void* const g_0000000141D68D80;   // 0x0000000141D68D80
void sub_00000001408208C0(void* pArg);   // 0x00000001408208C0

// 0x00000001407EEDC0
void sub_00000001407EEDC0(sub_00000001407EEDC0_Object* pObject)
{
    pObject->pVtable = g_0000000141D68D80;
    if (pObject->pHeld)
    {
        sub_00000001408208C0(pObject->pHeld);
    }

    pObject->pHeld = nullptr;
}
