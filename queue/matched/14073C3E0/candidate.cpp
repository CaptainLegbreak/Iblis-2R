// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_000000014073C3E0_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_000000014073C3E0_Object* g_0000000141DDCE00;   // 0x0000000141DDCE00
extern void* g_0000000141EF8418;   // 0x0000000141EF8418

// 0x000000014073C3E0
void sub_000000014073C3E0()
{
    if (g_0000000141DDCE00)
        g_0000000141DDCE00->Destroy(1);
    sub_000000014073C3E0_Object* pObject = (sub_000000014073C3E0_Object*)g_0000000141EF8418;
    if (pObject)
        pObject->Destroy(1);
}
