// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001413A11D0
{
    virtual ~Deletable_00000001413A11D0();
};

extern Deletable_00000001413A11D0* g_0000000141D218C0;   // 0x0000000141D218C0
extern Deletable_00000001413A11D0* g_0000000141D218B8;   // 0x0000000141D218B8
extern Deletable_00000001413A11D0* g_0000000141D218B0;   // 0x0000000141D218B0

// 0x00000001413A11D0
void sub_00000001413A11D0()
{
    delete g_0000000141D218C0;
    delete g_0000000141D218B8;
    delete g_0000000141D218B0;
}
