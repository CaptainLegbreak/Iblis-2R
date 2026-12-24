// Deletes two global objects through their virtual destructors (an atexit destructor of a pair of owned globals).
struct Deletable_00000001413957F0
{
    virtual ~Deletable_00000001413957F0();
};

extern Deletable_00000001413957F0* g_0000000141D21848;   // 0x0000000141D21848
extern Deletable_00000001413957F0* g_0000000141D21840;   // 0x0000000141D21840

// 0x00000001413957F0
void sub_00000001413957F0()
{
    delete g_0000000141D21848;
    delete g_0000000141D21840;
}
