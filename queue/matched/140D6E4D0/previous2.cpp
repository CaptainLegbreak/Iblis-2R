struct Object_140D6E4D0
{
    virtual ~Object_140D6E4D0();
};

extern Object_140D6E4D0* ItemMoved_default_instance_;   // 0x0000000141DEB8A8
extern void* ItemMoved_reflection_;   // 0x0000000141F64D08

// 0x0000000140D6E4D0
void sub_0000000140D6E4D0()
{
    delete ItemMoved_default_instance_;
    delete (Object_140D6E4D0*)ItemMoved_reflection_;
}
