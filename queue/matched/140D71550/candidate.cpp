// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140D71550
{
    virtual ~Deletable_0000000140D71550();
};

extern Deletable_0000000140D71550* SkillPointUsed_default_instance_;   // 0x0000000141DEB8C0
extern Deletable_0000000140D71550* g_0000000141F64D60;   // 0x0000000141F64D60
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern void* SkillPointUsed_SkillUpdateDetails_default_instance_;   // 0x0000000141DEB8C8
extern Deletable_0000000140D71550* g_0000000141F64D48;   // 0x0000000141F64D48
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000140D71550
void sub_0000000140D71550()
{
    delete SkillPointUsed_default_instance_;
    delete g_0000000141F64D60;
    delete ((Deletable_0000000140D71550*)SkillPointUsed_SkillUpdateDetails_default_instance_);
    delete g_0000000141F64D48;
}
