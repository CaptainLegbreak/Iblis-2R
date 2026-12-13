class Object_00000001413FA360
{
public:
    virtual ~Object_00000001413FA360();
};
extern Object_00000001413FA360* g_0000000141E10890;   // 0x0000000141E10890
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_00000001413FA360* g_0000000141E10888;   // 0x0000000141E10888
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x00000001413FA360
void sub_00000001413FA360()
{
    delete g_0000000141E10890;
    delete g_0000000141E10888;
}
