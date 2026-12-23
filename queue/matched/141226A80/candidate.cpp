// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141226A80
{
    virtual ~Deletable_0000000141226A80();
};

extern Deletable_0000000141226A80* g_0000000141E0FFB0;   // 0x0000000141E0FFB0
extern Deletable_0000000141226A80* ContentHandle_reflection_;   // 0x0000000141F67248
extern Deletable_0000000141226A80* TitleIconContentHandle_default_instance_;   // 0x0000000141E0FFA8
extern Deletable_0000000141226A80* TitleIconContentHandle_reflection_;   // 0x0000000141F67258

// 0x0000000141226A80
void sub_0000000141226A80()
{
    delete g_0000000141E0FFB0;
    delete ContentHandle_reflection_;
    delete TitleIconContentHandle_default_instance_;
    delete TitleIconContentHandle_reflection_;
}
