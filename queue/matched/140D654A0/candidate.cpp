// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140D654A0_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140D654A0_Object* g_0000000141DEB860;   // 0x0000000141DEB860
extern void* g_0000000141F64C30;   // 0x0000000141F64C30

// 0x0000000140D654A0
void sub_0000000140D654A0()
{
    if (g_0000000141DEB860)
        g_0000000141DEB860->Destroy(1);
    sub_0000000140D654A0_Object* pObject = (sub_0000000140D654A0_Object*)g_0000000141F64C30;
    if (pObject)
        pObject->Destroy(1);
}
