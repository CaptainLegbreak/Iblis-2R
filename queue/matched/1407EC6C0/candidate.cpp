typedef void (*Free_00000001407EC6C0)(void* pMemory, int nFlags);
extern Free_00000001407EC6C0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

class Object_1407EC6C0
{
public:
    virtual void Destroy(int nFlags);
    char pad_0008[0xC];             // 0x08
    // non-original: volatile stands for what makes the original read and shift the flags before the call.
    unsigned char volatile nFlags;        // 0x14
};

// 0x00000001407EC6C0
void sub_00000001407EC6C0(Object_1407EC6C0* pObject)
{
    bool bStatic = (pObject->nFlags >> 6) & 1;
    pObject->Destroy(0);
    if (!bStatic)
    {
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(pObject, 0);
        }
        else
        {
            sub_00000001407E3030(pObject, 0);
        }
    }
}
