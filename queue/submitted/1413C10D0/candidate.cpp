// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001413C10D0
{
    virtual ~Deletable_00000001413C10D0();
};

extern Deletable_00000001413C10D0* g_0000000141E10638;   // 0x0000000141E10638
extern Deletable_00000001413C10D0* g_0000000141E10648;   // 0x0000000141E10648
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413C10D0* g_0000000141E10650;   // 0x0000000141E10650
extern Deletable_00000001413C10D0* g_0000000141E10640;   // 0x0000000141E10640
extern Deletable_00000001413C10D0* g_0000000141E10658;   // 0x0000000141E10658
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413C10D0* g_0000000141E10660;   // 0x0000000141E10660
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413C10D0* g_0000000141E10668;   // 0x0000000141E10668
// iblis: differs used here through its own type; the other unit only handles the pointer

// 0x00000001413C10D0
void sub_00000001413C10D0()
{
    delete g_0000000141E10638;
    delete g_0000000141E10648;
    delete g_0000000141E10650;
    delete g_0000000141E10640;
    delete g_0000000141E10658;
    delete g_0000000141E10660;
    delete g_0000000141E10668;
}
