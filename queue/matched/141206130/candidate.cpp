// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141206130
{
    virtual ~Deletable_0000000141206130();
};

extern Deletable_0000000141206130* Score_default_instance_;   // 0x0000000141E0FE48
extern Deletable_0000000141206130* g_0000000141F66F70;   // 0x0000000141F66F70
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141206130* Rank_default_instance_;   // 0x0000000141E0FE50
extern Deletable_0000000141206130* g_0000000141F66F58;   // 0x0000000141F66F58
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000141206130
void sub_0000000141206130()
{
    delete Score_default_instance_;
    delete g_0000000141F66F70;
    delete Rank_default_instance_;
    delete g_0000000141F66F58;
}
