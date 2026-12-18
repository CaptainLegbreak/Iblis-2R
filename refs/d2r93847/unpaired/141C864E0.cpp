// Exit-time destructor of an optional global object: destroys 0x14246E318 through its first virtual slot (flags 0)
// when the flag 0x14246E328 says it was constructed, then clears the flag. Written from the disassembly as a plain
// function.

struct sub_0000000141C864E0_Object;

struct sub_0000000141C864E0_ObjectVTable
{
    void (*pfDestroy)(sub_0000000141C864E0_Object* pThis, unsigned int nFlags);   // +0x00
};

struct sub_0000000141C864E0_Object
{
    const sub_0000000141C864E0_ObjectVTable* pVTable;
};

extern sub_0000000141C864E0_Object g_000000014246E318;   // 0x000000014246E318
extern bool g_000000014246E328;   // 0x000000014246E328

// 0x0000000141C864E0
void sub_0000000141C864E0()
{
    if (g_000000014246E328)
    {
        g_000000014246E318.pVTable->pfDestroy(&g_000000014246E318, 0);
    }

    g_000000014246E328 = false;
}
