// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140D697E0
{
    virtual ~Deletable_0000000140D697E0();
};

extern Deletable_0000000140D697E0* PlayerActivityChanged_default_instance_;   // 0x0000000141DEB888
extern Deletable_0000000140D697E0* g_0000000141F64CA0;   // 0x0000000141F64CA0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000140D697E0* g_0000000141DEB880;   // 0x0000000141DEB880
extern Deletable_0000000140D697E0* g_0000000141F64CA8;   // 0x0000000141F64CA8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000140D697E0
void sub_0000000140D697E0()
{
    delete PlayerActivityChanged_default_instance_;
    delete g_0000000141F64CA0;
    delete g_0000000141DEB880;
    delete g_0000000141F64CA8;
}
