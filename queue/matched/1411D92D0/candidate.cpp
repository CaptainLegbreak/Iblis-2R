// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411D92D0
{
    virtual ~Deletable_00000001411D92D0();
};

extern Deletable_00000001411D92D0* g_0000000141E0FC80;   // 0x0000000141E0FC80
extern Deletable_00000001411D92D0* g_0000000141F66BA0;   // 0x0000000141F66BA0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411D92D0* g_0000000141E0FC60;   // 0x0000000141E0FC60
extern Deletable_00000001411D92D0* g_0000000141F66B90;   // 0x0000000141F66B90
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411D92D0* g_0000000141E0FC58;   // 0x0000000141E0FC58
extern Deletable_00000001411D92D0* g_0000000141F66B68;   // 0x0000000141F66B68
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411D92D0* g_0000000141E0FC78;   // 0x0000000141E0FC78
extern Deletable_00000001411D92D0* g_0000000141F66B50;   // 0x0000000141F66B50
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411D92D0* g_0000000141E0FC68;   // 0x0000000141E0FC68
extern Deletable_00000001411D92D0* g_0000000141F66B78;   // 0x0000000141F66B78
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411D92D0* g_0000000141E0FC70;   // 0x0000000141E0FC70
extern Deletable_00000001411D92D0* g_0000000141F66BA8;   // 0x0000000141F66BA8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001411D92D0
void sub_00000001411D92D0()
{
    delete g_0000000141E0FC80;
    delete g_0000000141F66BA0;
    delete g_0000000141E0FC60;
    delete g_0000000141F66B90;
    delete g_0000000141E0FC58;
    delete g_0000000141F66B68;
    delete g_0000000141E0FC78;
    delete g_0000000141F66B50;
    delete g_0000000141E0FC68;
    delete g_0000000141F66B78;
    delete g_0000000141E0FC70;
    delete g_0000000141F66BA8;
}
