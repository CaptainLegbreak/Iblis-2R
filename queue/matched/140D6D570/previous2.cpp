struct Object_140D6D570
{
    virtual ~Object_140D6D570();
};

extern Object_140D6D570* ItemDropped_default_instance_;   // 0x0000000141DEB8A0
extern void* ItemDropped_reflection_;   // 0x0000000141F64CE0

// 0x0000000140D6D570
void sub_0000000140D6D570()
{
    delete ItemDropped_default_instance_;
    delete (Object_140D6D570*)ItemDropped_reflection_;
}
