class Object_00000001413F1C60
{
public:
    virtual ~Object_00000001413F1C60();
};
extern Object_00000001413F1C60* g_0000000141E10848;   // 0x0000000141E10848
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_00000001413F1C60* g_0000000141E10850;   // 0x0000000141E10850
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x00000001413F1C60
void sub_00000001413F1C60()
{
    delete g_0000000141E10848;
    delete g_0000000141E10850;
}
