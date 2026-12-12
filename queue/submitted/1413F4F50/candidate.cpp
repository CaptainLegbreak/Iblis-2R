// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001413F4F50
{
    virtual ~Deletable_00000001413F4F50();
};

extern Deletable_00000001413F4F50* g_0000000141E10870;   // 0x0000000141E10870
extern Deletable_00000001413F4F50* g_0000000141E10878;   // 0x0000000141E10878
extern Deletable_00000001413F4F50* g_0000000141E10868;   // 0x0000000141E10868

// 0x00000001413F4F50
void sub_00000001413F4F50()
{
    delete g_0000000141E10870;
    delete g_0000000141E10878;
    delete g_0000000141E10868;
}
