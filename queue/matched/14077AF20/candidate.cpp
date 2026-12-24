typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called like the free hook, with the object and a zero flag

struct sub_000000014077AF20_Obj
{
    virtual void Destroy(int nFlags);
};

extern bool g_0000000141E0ABBE;   // 0x0000000141E0ABBE
extern sub_000000014077AF20_Obj* g_0000000141CFAEE8;   // 0x0000000141CFAEE8

// Destroys and frees the global object if it was created, then clears it.
// 0x000000014077AF20
void sub_000000014077AF20()
{
    if (g_0000000141E0ABBE)
    {
        sub_000000014077AF20_Obj* pObj = g_0000000141CFAEE8;
        if (pObj)
        {
            pObj->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pObj, 0);
            else
                sub_0000000140771F10(pObj, 0);
        }
        g_0000000141E0ABBE = false;
    }
    g_0000000141CFAEE8 = 0;
}
