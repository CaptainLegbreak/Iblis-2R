// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412C2E70
{
    virtual ~Deletable_00000001412C2E70();
};

extern Deletable_00000001412C2E70* g_0000000141E10590;   // 0x0000000141E10590
extern Deletable_00000001412C2E70* UnsignedIntRange_reflection_;   // 0x0000000141F67F10
extern Deletable_00000001412C2E70* g_0000000141E10580;   // 0x0000000141E10580
extern Deletable_00000001412C2E70* SignedIntRange_reflection_;   // 0x0000000141F67F28
extern Deletable_00000001412C2E70* g_0000000141E10588;   // 0x0000000141E10588
extern Deletable_00000001412C2E70* FloatRange_reflection_;   // 0x0000000141F67F00

// 0x00000001412C2E70
void sub_00000001412C2E70()
{
    delete g_0000000141E10590;
    delete UnsignedIntRange_reflection_;
    delete g_0000000141E10580;
    delete SignedIntRange_reflection_;
    delete g_0000000141E10588;
    delete FloatRange_reflection_;
}
