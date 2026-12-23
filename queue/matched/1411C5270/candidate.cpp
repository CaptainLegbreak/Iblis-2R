// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411C5270
{
    virtual ~Deletable_00000001411C5270();
};

extern Deletable_00000001411C5270* g_0000000141E0FB80;   // 0x0000000141E0FB80
extern Deletable_00000001411C5270* g_0000000141F66958;   // 0x0000000141F66958
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern void* Identity_default_instance_;   // 0x0000000141E0FB78
extern Deletable_00000001411C5270* g_0000000141F66978;   // 0x0000000141F66978
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001411C5270
void sub_00000001411C5270()
{
    delete g_0000000141E0FB80;
    delete g_0000000141F66958;
    delete ((Deletable_00000001411C5270*)Identity_default_instance_);
    delete g_0000000141F66978;
}
