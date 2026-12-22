// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140732F30_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140732F30_Object* g_0000000141DDCDD0;   // 0x0000000141DDCDD0
extern void* g_0000000141EF8390;   // 0x0000000141EF8390

// 0x0000000140732F30
void sub_0000000140732F30()
{
    if (g_0000000141DDCDD0)
        g_0000000141DDCDD0->Destroy(1);
    sub_0000000140732F30_Object* pObject = (sub_0000000140732F30_Object*)g_0000000141EF8390;
    if (pObject)
        pObject->Destroy(1);
}
