class Object_00000001412ABC80
{
public:
    virtual ~Object_00000001412ABC80();
};
extern void* Identity_default_instance_;   // 0x0000000141E104C0
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_00000001412ABC80* g_0000000141F67D70;   // 0x0000000141F67D70
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x00000001412ABC80
void sub_00000001412ABC80()
{
    delete ((Object_00000001412ABC80*)Identity_default_instance_);
    delete g_0000000141F67D70;
}
