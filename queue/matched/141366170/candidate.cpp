// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141366170
{
    virtual ~Deletable_0000000141366170();
};

extern Deletable_0000000141366170* g_0000000141D21668;   // 0x0000000141D21668
extern Deletable_0000000141366170* g_0000000141D21660;   // 0x0000000141D21660
extern Deletable_0000000141366170* g_0000000141D21658;   // 0x0000000141D21658

// 0x0000000141366170
void sub_0000000141366170()
{
    delete g_0000000141D21668;
    delete g_0000000141D21660;
    delete g_0000000141D21658;
}
