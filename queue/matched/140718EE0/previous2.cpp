struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Owned_140718EE0* D2RServicesLoginAttempt_default_instance_;   // 0x0000000141DDCD28
extern void* D2RServicesLoginAttempt_reflection_;   // 0x0000000141EF81D0

// 0x0000000140718EE0
void sub_0000000140718EE0()
{
    delete D2RServicesLoginAttempt_default_instance_;
    delete static_cast<Owned_140718EE0*>(D2RServicesLoginAttempt_reflection_);
}
