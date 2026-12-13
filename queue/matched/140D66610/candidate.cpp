// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140D66610_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140D66610_Object* g_0000000141DEB868;   // 0x0000000141DEB868
extern void* g_0000000141F64C48;   // 0x0000000141F64C48

// 0x0000000140D66610
void sub_0000000140D66610()
{
    if (g_0000000141DEB868)
        g_0000000141DEB868->Destroy(1);
    sub_0000000140D66610_Object* pObject = (sub_0000000140D66610_Object*)g_0000000141F64C48;
    if (pObject)
        pObject->Destroy(1);
}
