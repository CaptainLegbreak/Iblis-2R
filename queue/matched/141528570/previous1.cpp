class Object_0000000141528570
{
public:
    virtual ~Object_0000000141528570();
};
extern Object_0000000141528570* g_0000000141E113C0;   // 0x0000000141E113C0
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_0000000141528570* g_0000000141E113B8;   // 0x0000000141E113B8
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x0000000141528570
void sub_0000000141528570()
{
    delete g_0000000141E113C0;
    delete g_0000000141E113B8;
}
