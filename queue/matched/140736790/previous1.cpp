// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140736790_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140736790_Object* g_0000000141DDCDD8;   // 0x0000000141DDCDD8
extern void* g_0000000141EF83A8;   // 0x0000000141EF83A8

// 0x0000000140736790
void sub_0000000140736790()
{
    if (g_0000000141DDCDD8)
        g_0000000141DDCDD8->Destroy(1);
    sub_0000000140736790_Object* pObject = (sub_0000000140736790_Object*)g_0000000141EF83A8;
    if (pObject)
        pObject->Destroy(1);
}
