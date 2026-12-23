// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141286370
{
    virtual ~Deletable_0000000141286370();
};

extern Deletable_0000000141286370* LogonRequest_default_instance_;   // 0x0000000141E10350
extern Deletable_0000000141286370* g_0000000141F67A70;   // 0x0000000141F67A70
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141286370* g_0000000141E10358;   // 0x0000000141E10358
extern Deletable_0000000141286370* g_0000000141F67A40;   // 0x0000000141F67A40
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141286370* g_0000000141E10360;   // 0x0000000141E10360
extern Deletable_0000000141286370* g_0000000141F67A58;   // 0x0000000141F67A58
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141286370* g_0000000141E10348;   // 0x0000000141E10348
extern Deletable_0000000141286370* g_0000000141F67A30;   // 0x0000000141F67A30
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000141286370
void sub_0000000141286370()
{
    delete LogonRequest_default_instance_;
    delete g_0000000141F67A70;
    delete g_0000000141E10358;
    delete g_0000000141F67A40;
    delete g_0000000141E10360;
    delete g_0000000141F67A58;
    delete g_0000000141E10348;
    delete g_0000000141F67A30;
}
