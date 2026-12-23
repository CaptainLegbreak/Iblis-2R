// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141206130
{
    virtual ~Deletable_0000000141206130();
};

extern Deletable_0000000141206130* Score_default_instance_;   // 0x0000000141E0FE48
extern Deletable_0000000141206130* Score_reflection_;   // 0x0000000141F66F70
extern Deletable_0000000141206130* Rank_default_instance_;   // 0x0000000141E0FE50
extern Deletable_0000000141206130* Rank_reflection_;   // 0x0000000141F66F58

// 0x0000000141206130
void sub_0000000141206130()
{
    delete Score_default_instance_;
    delete Score_reflection_;
    delete Rank_default_instance_;
    delete Rank_reflection_;
}
