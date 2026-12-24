typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Object_0000000140F242E0
{
    virtual void Destroy(int nFlags);
};

extern Object_0000000140F242E0* g_0000000141D1FE20;   // 0x0000000141D1FE20

// 0x0000000140F242E0
void sub_0000000140F242E0()
{
    Object_0000000140F242E0* pObject = g_0000000141D1FE20;
    if (pObject)
    {
        pObject->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pObject, 0);
        else
            sub_0000000140771F10(pObject, 0);
    }
    g_0000000141D1FE20 = nullptr;
}
