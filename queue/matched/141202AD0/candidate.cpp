// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141202AD0
{
    virtual ~Deletable_0000000141202AD0();
};

extern Deletable_0000000141202AD0* g_0000000141E0FE40;   // 0x0000000141E0FE40
extern Deletable_0000000141202AD0* g_0000000141F66F28;   // 0x0000000141F66F28
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141202AD0* g_0000000141E0FE38;   // 0x0000000141E0FE38
extern Deletable_0000000141202AD0* g_0000000141F66F30;   // 0x0000000141F66F30
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141202AD0* g_0000000141E0FE30;   // 0x0000000141E0FE30
extern Deletable_0000000141202AD0* g_0000000141F66F38;   // 0x0000000141F66F38
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000141202AD0
void sub_0000000141202AD0()
{
    delete g_0000000141E0FE40;
    delete g_0000000141F66F28;
    delete g_0000000141E0FE38;
    delete g_0000000141F66F30;
    delete g_0000000141E0FE30;
    delete g_0000000141F66F38;
}
