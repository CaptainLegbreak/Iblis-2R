struct Owned_140712390
{
    virtual ~Owned_140712390();
};

extern Owned_140712390* BGSLoginAttempt_default_instance_;   // 0x0000000141DDCD10
extern void* BGSLoginAttempt_reflection_;   // 0x0000000141EF7188

// 0x0000000140712390
void sub_0000000140712390()
{
    delete BGSLoginAttempt_default_instance_;
    delete static_cast<Owned_140712390*>(BGSLoginAttempt_reflection_);
}
