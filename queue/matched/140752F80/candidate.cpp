class Object_0000000140752F80
{
public:
    virtual ~Object_0000000140752F80();
};
extern Object_0000000140752F80* g_0000000141DDCE88;   // 0x0000000141DDCE88
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_0000000140752F80* g_0000000141EF85A0;   // 0x0000000141EF85A0
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x0000000140752F80
void sub_0000000140752F80()
{
    delete g_0000000141DDCE88;
    delete g_0000000141EF85A0;
}
