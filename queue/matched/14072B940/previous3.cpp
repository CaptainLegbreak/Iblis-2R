struct sub_000000014072B990_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_000000014072B990_Object* LoadingScreenUpdated_default_instance_;   // 0x0000000141DDCDA0
extern void* LoadingScreenUpdated_descriptor_;   // 0x0000000141EF8310

void sub_000000014072B8B0(void* p1, void* p2);   // 0x000000014072B8B0
void protobuf_AddDesc_client_loading_screen_updated_2eproto();   // 0x000000014072B9D0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, sub_000000014072B990_Object* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014072B940
void* sub_000000014072B940(void* p1, void* p2)
{
    sub_000000014072B8B0(p1, p2);
    sub_000000014072B990_Object* pDescriptor = LoadingScreenUpdated_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_client_loading_screen_updated_2eproto();
        pDescriptor = LoadingScreenUpdated_default_instance_;
    }
    void* pName = LoadingScreenUpdated_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
