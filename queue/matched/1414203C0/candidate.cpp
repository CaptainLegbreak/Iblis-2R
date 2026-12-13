// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001414203C0
{
    virtual ~Deletable_00000001414203C0();
};

extern Deletable_00000001414203C0* g_0000000141E10A10;   // 0x0000000141E10A10
extern Deletable_00000001414203C0* g_0000000141E10A18;   // 0x0000000141E10A18
extern Deletable_00000001414203C0* g_0000000141E10A20;   // 0x0000000141E10A20

// 0x00000001414203C0
void sub_00000001414203C0()
{
    delete g_0000000141E10A10;
    delete g_0000000141E10A18;
    delete g_0000000141E10A20;
}
