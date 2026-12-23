// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140759270
{
    virtual ~Deletable_0000000140759270();
};

extern Deletable_0000000140759270* Skill_default_instance_;   // 0x0000000141DDCEB8
extern Deletable_0000000140759270* Skill_reflection_;   // 0x0000000141EF8620
extern Deletable_0000000140759270* g_0000000141DDCEC0;   // 0x0000000141DDCEC0
extern Deletable_0000000140759270* SkillState_reflection_;   // 0x0000000141EF8628

// 0x0000000140759270
void sub_0000000140759270()
{
    delete Skill_default_instance_;
    delete Skill_reflection_;
    delete g_0000000141DDCEC0;
    delete SkillState_reflection_;
}
