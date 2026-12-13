// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001413BCA90
{
    virtual ~Deletable_00000001413BCA90();
};

extern Deletable_00000001413BCA90* g_0000000141E105F8;   // 0x0000000141E105F8
extern Deletable_00000001413BCA90* g_0000000141E10610;   // 0x0000000141E10610
extern Deletable_00000001413BCA90* g_0000000141E10608;   // 0x0000000141E10608
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413BCA90* g_0000000141E10600;   // 0x0000000141E10600

// 0x00000001413BCA90
void sub_00000001413BCA90()
{
    delete g_0000000141E105F8;
    delete g_0000000141E10610;
    delete g_0000000141E10608;
    delete g_0000000141E10600;
}
