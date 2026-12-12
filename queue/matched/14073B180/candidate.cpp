// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_000000014073B180_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_000000014073B180_Object* g_0000000141DDCDF8;   // 0x0000000141DDCDF8
extern void* g_0000000141EF8400;   // 0x0000000141EF8400

// 0x000000014073B180
void sub_000000014073B180()
{
    if (g_0000000141DDCDF8)
        g_0000000141DDCDF8->Destroy(1);
    sub_000000014073B180_Object* pObject = (sub_000000014073B180_Object*)g_0000000141EF8400;
    if (pObject)
        pObject->Destroy(1);
}
