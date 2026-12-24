// Tears down the two singletons (the first through its own shutdown, the second through its deleting destructor) and clears the counters.
struct Owned_0000000140A556E0
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

void sub_0000000140A55730(void* pObject);   // 0x0000000140A55730

extern void* g_0000000141E36AC0;   // 0x0000000141E36AC0
extern Owned_0000000140A556E0* g_0000000141E36AC8;   // 0x0000000141E36AC8
extern int g_0000000141E36AB0;   // 0x0000000141E36AB0
extern int g_0000000141E36AB8;   // 0x0000000141E36AB8

// 0x0000000140A556E0
bool sub_0000000140A556E0()
{
    if (g_0000000141E36AC0)
    {
        sub_0000000140A55730(g_0000000141E36AC0);
    }
    g_0000000141E36AC0 = 0;
    if (g_0000000141E36AC8)
    {
        g_0000000141E36AC8->DeletingDestructor(1);
    }
    g_0000000141E36AC8 = 0;
    g_0000000141E36AB0 = 0;
    g_0000000141E36AB8 = 0;
    return true;
}
