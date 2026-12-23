class Object_000000014074FA30
{
public:
    virtual ~Object_000000014074FA30();
};
extern void* g_0000000141DDCE70;   // 0x0000000141DDCE70
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_000000014074FA30* g_0000000141EF8550;   // 0x0000000141EF8550
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x000000014074FA30
void sub_000000014074FA30()
{
    delete ((Object_000000014074FA30*)g_0000000141DDCE70);
    delete g_0000000141EF8550;
}
