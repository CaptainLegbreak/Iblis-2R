// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141223990
{
    virtual ~Deletable_0000000141223990();
};

extern Deletable_0000000141223990* g_0000000141E0FFA0;   // 0x0000000141E0FFA0
extern Deletable_0000000141223990* ContentHandleRequest_reflection_;   // 0x0000000141F67230
extern Deletable_0000000141223990* g_0000000141E0FF98;   // 0x0000000141E0FF98
extern Deletable_0000000141223990* GetTitleIconsRequest_reflection_;   // 0x0000000141F67208
extern Deletable_0000000141223990* g_0000000141E0FF90;   // 0x0000000141E0FF90
extern Deletable_0000000141223990* GetTitleIconsResponse_reflection_;   // 0x0000000141F67228

// 0x0000000141223990
void sub_0000000141223990()
{
    delete g_0000000141E0FFA0;
    delete ContentHandleRequest_reflection_;
    delete g_0000000141E0FF98;
    delete GetTitleIconsRequest_reflection_;
    delete g_0000000141E0FF90;
    delete GetTitleIconsResponse_reflection_;
}
