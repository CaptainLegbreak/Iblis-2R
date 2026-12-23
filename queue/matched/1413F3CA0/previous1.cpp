class Object_00000001413F3CA0
{
public:
    virtual ~Object_00000001413F3CA0();
};
extern Object_00000001413F3CA0* g_0000000141E10858;   // 0x0000000141E10858
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_00000001413F3CA0* g_0000000141E10860;   // 0x0000000141E10860
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x00000001413F3CA0
void sub_00000001413F3CA0()
{
    delete g_0000000141E10858;
    delete g_0000000141E10860;
}
