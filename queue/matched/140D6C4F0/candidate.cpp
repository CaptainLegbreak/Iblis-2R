// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140D6C4F0_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140D6C4F0_Object* g_0000000141DEB898;   // 0x0000000141DEB898
extern void* g_0000000141F64CC8;   // 0x0000000141F64CC8

// 0x0000000140D6C4F0
void sub_0000000140D6C4F0()
{
    if (g_0000000141DEB898)
        g_0000000141DEB898->Destroy(1);
    sub_0000000140D6C4F0_Object* pObject = (sub_0000000140D6C4F0_Object*)g_0000000141F64CC8;
    if (pObject)
        pObject->Destroy(1);
}
