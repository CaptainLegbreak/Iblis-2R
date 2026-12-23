// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141286370
{
    virtual ~Deletable_0000000141286370();
};

extern Deletable_0000000141286370* LogonRequest_default_instance_;   // 0x0000000141E10350
extern Deletable_0000000141286370* LogonRequest_reflection_;   // 0x0000000141F67A70
extern Deletable_0000000141286370* g_0000000141E10358;   // 0x0000000141E10358
extern Deletable_0000000141286370* VerifyAuthTokenRequest_reflection_;   // 0x0000000141F67A40
extern Deletable_0000000141286370* g_0000000141E10360;   // 0x0000000141E10360
extern Deletable_0000000141286370* GenerateAuthTokenRequest_reflection_;   // 0x0000000141F67A58
extern Deletable_0000000141286370* g_0000000141E10348;   // 0x0000000141E10348
extern Deletable_0000000141286370* GenerateAuthTokenResponse_reflection_;   // 0x0000000141F67A30

// 0x0000000141286370
void sub_0000000141286370()
{
    delete LogonRequest_default_instance_;
    delete LogonRequest_reflection_;
    delete g_0000000141E10358;
    delete VerifyAuthTokenRequest_reflection_;
    delete g_0000000141E10360;
    delete GenerateAuthTokenRequest_reflection_;
    delete g_0000000141E10348;
    delete GenerateAuthTokenResponse_reflection_;
}
