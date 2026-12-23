// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141223990
{
    virtual ~Deletable_0000000141223990();
};

extern Deletable_0000000141223990* g_0000000141E0FFA0;   // 0x0000000141E0FFA0
extern Deletable_0000000141223990* g_0000000141F67230;   // 0x0000000141F67230
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141223990* g_0000000141E0FF98;   // 0x0000000141E0FF98
extern Deletable_0000000141223990* g_0000000141F67208;   // 0x0000000141F67208
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141223990* g_0000000141E0FF90;   // 0x0000000141E0FF90
extern Deletable_0000000141223990* g_0000000141F67228;   // 0x0000000141F67228
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000141223990
void sub_0000000141223990()
{
    delete g_0000000141E0FFA0;
    delete g_0000000141F67230;
    delete g_0000000141E0FF98;
    delete g_0000000141F67208;
    delete g_0000000141E0FF90;
    delete g_0000000141F67228;
}
