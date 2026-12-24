typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

class Object_14077B5A0
{
public:
    virtual void Destroy(int nFlags);
    char pad_0008[0xC];             // 0x08
    // non-original: volatile stands for what makes the original read and shift the flags before the call.
    unsigned char volatile nFlags;        // 0x14
};

// 0x000000014077B5A0
void sub_000000014077B5A0(Object_14077B5A0* pObject)
{
    bool bStatic = (pObject->nFlags >> 6) & 1;
    pObject->Destroy(0);
    if (!bStatic)
    {
        if (g_0000000141CF8068)
        {
            g_0000000141CF8068(pObject, 0);
        }
        else
        {
            sub_0000000140771F10(pObject, 0);
        }
    }
}
