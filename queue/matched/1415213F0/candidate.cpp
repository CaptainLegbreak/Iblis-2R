class Object_00000001415213F0
{
public:
    virtual ~Object_00000001415213F0();
};
extern Object_00000001415213F0* g_0000000141E11398;   // 0x0000000141E11398
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_00000001415213F0* g_0000000141E11390;   // 0x0000000141E11390
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x00000001415213F0
void sub_00000001415213F0()
{
    delete g_0000000141E11398;
    delete g_0000000141E11390;
}
