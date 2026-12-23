class Object_0000000140750DB0
{
public:
    virtual ~Object_0000000140750DB0();
};
extern void* g_0000000141DDCE78;   // 0x0000000141DDCE78
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_0000000140750DB0* g_0000000141EF8560;   // 0x0000000141EF8560
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x0000000140750DB0
void sub_0000000140750DB0()
{
    delete ((Object_0000000140750DB0*)g_0000000141DDCE78);
    delete g_0000000141EF8560;
}
