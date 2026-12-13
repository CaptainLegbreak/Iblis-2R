// Tears down the two singletons (the first through its own shutdown, the second through its deleting destructor) and clears the counters.
struct Owned_0000000140ACF470
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

void sub_0000000140ACF4C0(void* pObject);   // 0x0000000140ACF4C0

extern void* g_0000000141F25D30;   // 0x0000000141F25D30
extern Owned_0000000140ACF470* g_0000000141F25D38;   // 0x0000000141F25D38
extern int g_0000000141F25D20;   // 0x0000000141F25D20
extern int g_0000000141F25D28;   // 0x0000000141F25D28

// 0x0000000140ACF470
bool sub_0000000140ACF470()
{
    if (g_0000000141F25D30)
    {
        sub_0000000140ACF4C0(g_0000000141F25D30);
    }
    g_0000000141F25D30 = 0;
    if (g_0000000141F25D38)
    {
        g_0000000141F25D38->DeletingDestructor(1);
    }
    g_0000000141F25D38 = 0;
    g_0000000141F25D20 = 0;
    g_0000000141F25D28 = 0;
    return true;
}
