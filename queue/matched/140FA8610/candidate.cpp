typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Object_0000000140FA8610
{
    virtual void Destroy(int nFlags);
};

extern Object_0000000140FA8610* g_0000000141E0F050;   // 0x0000000141E0F050

// 0x0000000140FA8610
void sub_0000000140FA8610()
{
    Object_0000000140FA8610* pObject = g_0000000141E0F050;
    if (pObject)
    {
        pObject->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pObject, 0);
        else
            sub_00000001407E3030(pObject, 0);
    }
    g_0000000141E0F050 = nullptr;
}
