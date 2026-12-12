// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_000000014072B990_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_000000014072B990_Object* g_0000000141DDCDA0;   // 0x0000000141DDCDA0
extern void* g_0000000141EF8300;   // 0x0000000141EF8300

// 0x000000014072B990
void sub_000000014072B990()
{
    if (g_0000000141DDCDA0)
        g_0000000141DDCDA0->Destroy(1);
    sub_000000014072B990_Object* pObject = (sub_000000014072B990_Object*)g_0000000141EF8300;
    if (pObject)
        pObject->Destroy(1);
}
