// Exit-time destructor of an optional global object: destroys 0x143BBF180 through its first virtual slot (flags 0)
// when the flag 0x143BBF698 says it was constructed, then clears the flag. Written from the disassembly as a plain
// function.

struct sub_0000000141CABF80_Object;

struct sub_0000000141CABF80_ObjectVTable
{
    void (*pfDestroy)(sub_0000000141CABF80_Object* pThis, unsigned int nFlags);   // +0x00
};

struct sub_0000000141CABF80_Object
{
    const sub_0000000141CABF80_ObjectVTable* pVTable;
};

extern sub_0000000141CABF80_Object g_0000000143BBF180;   // 0x0000000143BBF180
extern bool g_0000000143BBF698;   // 0x0000000143BBF698

// 0x0000000141CABF80
void sub_0000000141CABF80()
{
    if (g_0000000143BBF698)
    {
        g_0000000143BBF180.pVTable->pfDestroy(&g_0000000143BBF180, 0);
    }

    g_0000000143BBF698 = false;
}
