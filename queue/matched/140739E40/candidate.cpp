// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140739E40_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140739E40_Object* g_0000000141DDCDF0;   // 0x0000000141DDCDF0
extern void* g_0000000141EF83D8;   // 0x0000000141EF83D8

// 0x0000000140739E40
void sub_0000000140739E40()
{
    if (g_0000000141DDCDF0)
        g_0000000141DDCDF0->Destroy(1);
    sub_0000000140739E40_Object* pObject = (sub_0000000140739E40_Object*)g_0000000141EF83D8;
    if (pObject)
        pObject->Destroy(1);
}
