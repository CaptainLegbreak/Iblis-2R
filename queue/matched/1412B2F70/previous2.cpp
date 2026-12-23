// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412B2F70
{
    virtual ~Deletable_00000001412B2F70();
};

extern Deletable_00000001412B2F70* g_0000000141E104E8;   // 0x0000000141E104E8
extern Deletable_00000001412B2F70* g_0000000141F67DE8;   // 0x0000000141F67DE8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412B2F70* RoleState_default_instance_;   // 0x0000000141E104F0
extern Deletable_00000001412B2F70* g_0000000141F67DD8;   // 0x0000000141F67DD8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001412B2F70
void sub_00000001412B2F70()
{
    delete g_0000000141E104E8;
    delete g_0000000141F67DE8;
    delete RoleState_default_instance_;
    delete g_0000000141F67DD8;
}
