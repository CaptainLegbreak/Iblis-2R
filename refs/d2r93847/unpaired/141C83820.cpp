// Exit-time destructor of an optional global object: destroys 0x1432F0140 through its first virtual slot (flags 0)
// when the flag 0x1432F0658 says it was constructed, then clears the flag. Written from the disassembly as a plain
// function.

struct sub_0000000141C83820_Object;

struct sub_0000000141C83820_ObjectVTable
{
    void (*pfDestroy)(sub_0000000141C83820_Object* pThis, unsigned int nFlags);   // +0x00
};

struct sub_0000000141C83820_Object
{
    const sub_0000000141C83820_ObjectVTable* pVTable;
};

extern sub_0000000141C83820_Object g_00000001432F0140;   // 0x00000001432F0140
extern bool g_00000001432F0658;   // 0x00000001432F0658

// 0x0000000141C83820
void sub_0000000141C83820()
{
    if (g_00000001432F0658)
    {
        g_00000001432F0140.pVTable->pfDestroy(&g_00000001432F0140, 0);
    }

    g_00000001432F0658 = false;
}
