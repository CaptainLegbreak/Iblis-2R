class Object_000000014074C390
{
public:
    virtual ~Object_000000014074C390();
};
extern void* GlobalGameCreationSettings_default_instance_;   // 0x0000000141DDCE60
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_000000014074C390* g_0000000141EF8518;   // 0x0000000141EF8518
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x000000014074C390
void sub_000000014074C390()
{
    delete ((Object_000000014074C390*)GlobalGameCreationSettings_default_instance_);
    delete g_0000000141EF8518;
}
