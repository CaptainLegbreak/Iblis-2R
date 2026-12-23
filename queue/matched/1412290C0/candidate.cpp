// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412290C0
{
    virtual ~Deletable_00000001412290C0();
};

extern Deletable_00000001412290C0* g_0000000141E0FFD8;   // 0x0000000141E0FFD8
extern Deletable_00000001412290C0* BlockedPlayer_reflection_;   // 0x0000000141F67290
extern Deletable_00000001412290C0* g_0000000141E0FFD0;   // 0x0000000141E0FFD0
extern Deletable_00000001412290C0* BlockPlayerOptions_reflection_;   // 0x0000000141F67298
extern Deletable_00000001412290C0* g_0000000141E0FFC0;   // 0x0000000141E0FFC0
extern Deletable_00000001412290C0* UnblockPlayerOptions_reflection_;   // 0x0000000141F672A8
extern Deletable_00000001412290C0* g_0000000141E0FFC8;   // 0x0000000141E0FFC8
extern Deletable_00000001412290C0* UnblockPlayerAssignment_reflection_;   // 0x0000000141F67268
extern Deletable_00000001412290C0* g_0000000141E0FFB8;   // 0x0000000141E0FFB8
extern Deletable_00000001412290C0* BlockListState_reflection_;   // 0x0000000141F67260

// 0x00000001412290C0
void sub_00000001412290C0()
{
    delete g_0000000141E0FFD8;
    delete BlockedPlayer_reflection_;
    delete g_0000000141E0FFD0;
    delete BlockPlayerOptions_reflection_;
    delete g_0000000141E0FFC0;
    delete UnblockPlayerOptions_reflection_;
    delete g_0000000141E0FFC8;
    delete UnblockPlayerAssignment_reflection_;
    delete g_0000000141E0FFB8;
    delete BlockListState_reflection_;
}
