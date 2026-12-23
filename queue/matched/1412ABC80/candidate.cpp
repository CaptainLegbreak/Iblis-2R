class Object_00000001412ABC80
{
public:
    virtual ~Object_00000001412ABC80();
};
extern void* Identity_default_instance_;   // 0x0000000141E104C0
extern Object_00000001412ABC80* Identity_reflection_;   // 0x0000000141F67D70

// 0x00000001412ABC80
void sub_00000001412ABC80()
{
    delete ((Object_00000001412ABC80*)Identity_default_instance_);
    delete Identity_reflection_;
}
