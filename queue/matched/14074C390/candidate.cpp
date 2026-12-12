class Object_000000014074C390
{
public:
    virtual ~Object_000000014074C390();
};
extern Object_000000014074C390* g_0000000141DDCE60;   // 0x0000000141DDCE60
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_000000014074C390* g_0000000141EF8518;   // 0x0000000141EF8518
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x000000014074C390
void sub_000000014074C390()
{
    delete g_0000000141DDCE60;
    delete g_0000000141EF8518;
}
