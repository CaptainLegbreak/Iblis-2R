// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141256830
{
    virtual ~Deletable_0000000141256830();
};

extern Deletable_0000000141256830* g_0000000141E10160;   // 0x0000000141E10160
extern Deletable_0000000141256830* g_0000000141F67600;   // 0x0000000141F67600
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141256830* g_0000000141E10168;   // 0x0000000141E10168
extern Deletable_0000000141256830* g_0000000141F67620;   // 0x0000000141F67620
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000141256830
void sub_0000000141256830()
{
    delete g_0000000141E10160;
    delete g_0000000141F67600;
    delete g_0000000141E10168;
    delete g_0000000141F67620;
}
