// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140D786C0
{
    virtual ~Deletable_0000000140D786C0();
};

extern Deletable_0000000140D786C0* QuestRewardUpdate_default_instance_;   // 0x0000000141DEB8F0
extern Deletable_0000000140D786C0* g_0000000141F64DD0;   // 0x0000000141F64DD0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000140D786C0* g_0000000141DEB8E8;   // 0x0000000141DEB8E8
extern Deletable_0000000140D786C0* g_0000000141F64DB8;   // 0x0000000141F64DB8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000140D786C0
void sub_0000000140D786C0()
{
    delete QuestRewardUpdate_default_instance_;
    delete g_0000000141F64DD0;
    delete g_0000000141DEB8E8;
    delete g_0000000141F64DB8;
}
