// Exit-time destructor of an optional global object: destroys 0x1427D0758 through its first virtual slot (flags 0)
// when the flag 0x1427D0768 says it was constructed, then clears the flag. Written from the disassembly as a plain
// function.

struct sub_0000000141C897D0_Object;

struct sub_0000000141C897D0_ObjectVTable
{
    void (*pfDestroy)(sub_0000000141C897D0_Object* pThis, unsigned int nFlags);   // +0x00
};

struct sub_0000000141C897D0_Object
{
    const sub_0000000141C897D0_ObjectVTable* pVTable;
};

extern sub_0000000141C897D0_Object g_00000001427D0758;   // 0x00000001427D0758
extern bool g_00000001427D0768;   // 0x00000001427D0768

// 0x0000000141C897D0
void sub_0000000141C897D0()
{
    if (g_00000001427D0768)
    {
        g_00000001427D0758.pVTable->pfDestroy(&g_00000001427D0758, 0);
    }

    g_00000001427D0768 = false;
}
