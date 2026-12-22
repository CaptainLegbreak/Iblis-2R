typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Frees a block through the installed free hook, or the default free.
inline void FreeBlock_140F3BC00(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// A buffer pointer that frees its block when released.
struct Buffer_140F3BC00
{
    void* pData;

    void Release()
    {
        if (pData)
        {
            FreeBlock_140F3BC00(pData);
            pData = nullptr;
        }
    }
};

struct Object_140F3BC00
{
    char pad00[0x10];
    Buffer_140F3BC00 tBuffer10;     // 0x10
    char pad18[8];
    Buffer_140F3BC00 tBuffer20;     // 0x20
    char pad28[0x10];
    Buffer_140F3BC00 tBuffer38;     // 0x38
    char pad40[8];
    Buffer_140F3BC00 tBuffer48;     // 0x48
    char pad50[8];
    Buffer_140F3BC00 tBuffer58;     // 0x58
    char pad60[0x10];
    Buffer_140F3BC00 tBuffer70;     // 0x70
};

// Frees the object's six buffers, last first.
// 0x0000000140F3BC00
void sub_0000000140F3BC00(Object_140F3BC00* pObject)
{
    pObject->tBuffer70.Release();
    pObject->tBuffer58.Release();
    pObject->tBuffer48.Release();
    pObject->tBuffer38.Release();
    pObject->tBuffer20.Release();
    pObject->tBuffer10.Release();
}
