typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Frees a block through the installed free hook, or the default free.
inline void FreeBlock_140EB78D0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A buffer pointer that frees its block when released.
struct Buffer_140EB78D0
{
    void* pData;

    void Release()
    {
        if (pData)
        {
            FreeBlock_140EB78D0(pData);
            pData = nullptr;
        }
    }
};

struct Object_140EB78D0
{
    char pad00[0x10];
    Buffer_140EB78D0 tBuffer10;     // 0x10
    char pad18[8];
    Buffer_140EB78D0 tBuffer20;     // 0x20
    char pad28[0x10];
    Buffer_140EB78D0 tBuffer38;     // 0x38
    char pad40[8];
    Buffer_140EB78D0 tBuffer48;     // 0x48
    char pad50[8];
    Buffer_140EB78D0 tBuffer58;     // 0x58
    char pad60[0x10];
    Buffer_140EB78D0 tBuffer70;     // 0x70
};

// Frees the object's six buffers, last first.
// 0x0000000140EB78D0
void sub_0000000140EB78D0(Object_140EB78D0* pObject)
{
    pObject->tBuffer70.Release();
    pObject->tBuffer58.Release();
    pObject->tBuffer48.Release();
    pObject->tBuffer38.Release();
    pObject->tBuffer20.Release();
    pObject->tBuffer10.Release();
}
