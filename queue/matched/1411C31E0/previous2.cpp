// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411C31E0
{
    virtual ~Deletable_00000001411C31E0();
};

extern Deletable_00000001411C31E0* g_0000000141E0FB68;   // 0x0000000141E0FB68
extern Deletable_00000001411C31E0* g_0000000141F66938;   // 0x0000000141F66938
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411C31E0* g_0000000141E0FB60;   // 0x0000000141E0FB60
extern Deletable_00000001411C31E0* g_0000000141F66950;   // 0x0000000141F66950
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411C31E0* GetAllValuesForAttributeRequest_default_instance_;   // 0x0000000141E0FB58
extern Deletable_00000001411C31E0* g_0000000141F66928;   // 0x0000000141F66928
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411C31E0* g_0000000141E0FB70;   // 0x0000000141E0FB70
extern Deletable_00000001411C31E0* g_0000000141F66920;   // 0x0000000141F66920
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001411C31E0
void sub_00000001411C31E0()
{
    delete g_0000000141E0FB68;
    delete g_0000000141F66938;
    delete g_0000000141E0FB60;
    delete g_0000000141F66950;
    delete GetAllValuesForAttributeRequest_default_instance_;
    delete g_0000000141F66928;
    delete g_0000000141E0FB70;
    delete g_0000000141F66920;
}
