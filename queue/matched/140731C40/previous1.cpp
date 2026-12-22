// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140731C40_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140731C40_Object* g_0000000141DDCDC8;   // 0x0000000141DDCDC8
extern void* g_0000000141EF8378;   // 0x0000000141EF8378

// 0x0000000140731C40
void sub_0000000140731C40()
{
    if (g_0000000141DDCDC8)
        g_0000000141DDCDC8->Destroy(1);
    sub_0000000140731C40_Object* pObject = (sub_0000000140731C40_Object*)g_0000000141EF8378;
    if (pObject)
        pObject->Destroy(1);
}
