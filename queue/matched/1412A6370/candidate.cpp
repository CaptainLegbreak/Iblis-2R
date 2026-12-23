class Object_00000001412A6370
{
public:
    virtual ~Object_00000001412A6370();
};
extern void* g_0000000141E10490;   // 0x0000000141E10490
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_00000001412A6370* g_0000000141F67CF8;   // 0x0000000141F67CF8
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x00000001412A6370
void sub_00000001412A6370()
{
    delete ((Object_00000001412A6370*)g_0000000141E10490);
    delete g_0000000141F67CF8;
}
