// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140D6B590_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140D6B590_Object* g_0000000141DEB890;   // 0x0000000141DEB890
extern void* g_0000000141F64CC0;   // 0x0000000141F64CC0

// 0x0000000140D6B590
void sub_0000000140D6B590()
{
    if (g_0000000141DEB890)
        g_0000000141DEB890->Destroy(1);
    sub_0000000140D6B590_Object* pObject = (sub_0000000140D6B590_Object*)g_0000000141F64CC0;
    if (pObject)
        pObject->Destroy(1);
}
