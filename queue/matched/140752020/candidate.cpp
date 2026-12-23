class Object_0000000140752020
{
public:
    virtual ~Object_0000000140752020();
};
extern void* g_0000000141DDCE80;   // 0x0000000141DDCE80
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_0000000140752020* g_0000000141EF8578;   // 0x0000000141EF8578
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x0000000140752020
void sub_0000000140752020()
{
    delete ((Object_0000000140752020*)g_0000000141DDCE80);
    delete g_0000000141EF8578;
}
