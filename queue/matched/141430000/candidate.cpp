// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141430000
{
    virtual ~Deletable_0000000141430000();
};

extern Deletable_0000000141430000* g_0000000141E10AC8;   // 0x0000000141E10AC8
extern Deletable_0000000141430000* g_0000000141E10AD0;   // 0x0000000141E10AD0
extern Deletable_0000000141430000* g_0000000141E10AC0;   // 0x0000000141E10AC0

// 0x0000000141430000
void sub_0000000141430000()
{
    delete g_0000000141E10AC8;
    delete g_0000000141E10AD0;
    delete g_0000000141E10AC0;
}
