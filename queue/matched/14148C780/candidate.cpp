// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014148C780
{
    virtual ~Deletable_000000014148C780();
};

extern Deletable_000000014148C780* g_0000000141D22158;   // 0x0000000141D22158
extern Deletable_000000014148C780* g_0000000141D22150;   // 0x0000000141D22150
extern Deletable_000000014148C780* g_0000000141D22148;   // 0x0000000141D22148

// 0x000000014148C780
void sub_000000014148C780()
{
    delete g_0000000141D22158;
    delete g_0000000141D22150;
    delete g_0000000141D22148;
}
