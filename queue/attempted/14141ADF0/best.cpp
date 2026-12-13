// Deletes two global objects through their virtual destructors (an atexit destructor of a pair of owned globals).
struct Deletable_000000014141ADF0
{
    virtual ~Deletable_000000014141ADF0();
};

extern Deletable_000000014141ADF0* g_0000000141E109D8;   // 0x0000000141E109D8
extern Deletable_000000014141ADF0* g_0000000141E109E0;   // 0x0000000141E109E0

// 0x000000014141ADF0
void sub_000000014141ADF0()
{
    delete g_0000000141E109D8;
    delete g_0000000141E109E0;
}
