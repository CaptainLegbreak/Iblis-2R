class Object_000000014074D1F0
{
public:
    virtual ~Object_000000014074D1F0();
};
extern void* g_0000000141DDCE68;   // 0x0000000141DDCE68
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_000000014074D1F0* g_0000000141EF8530;   // 0x0000000141EF8530
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x000000014074D1F0
void sub_000000014074D1F0()
{
    delete ((Object_000000014074D1F0*)g_0000000141DDCE68);
    delete g_0000000141EF8530;
}
