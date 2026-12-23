struct Owned_140721270
{
    virtual ~Owned_140721270();
};

extern Owned_140721270* BGSDisconnect_default_instance_;   // 0x0000000141DDCD60
extern void* BGSDisconnect_reflection_;   // 0x0000000141EF8258

// 0x0000000140721270
void sub_0000000140721270()
{
    delete BGSDisconnect_default_instance_;
    delete static_cast<Owned_140721270*>(BGSDisconnect_reflection_);
}
