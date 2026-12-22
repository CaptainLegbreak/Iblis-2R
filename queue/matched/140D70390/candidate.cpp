struct Object_140D70390
{
    virtual ~Object_140D70390();
};

extern Object_140D70390* ItemSocketed_default_instance_;   // 0x0000000141DEB8B8
extern void* ItemSocketed_reflection_;   // 0x0000000141F64D28

// 0x0000000140D70390
void sub_0000000140D70390()
{
    delete ItemSocketed_default_instance_;
    delete (Object_140D70390*)ItemSocketed_reflection_;
}
