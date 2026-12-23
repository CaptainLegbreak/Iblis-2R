class Object_00000001412A6D90
{
public:
    virtual ~Object_00000001412A6D90();
};
extern void* g_0000000141E10498;   // 0x0000000141E10498
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_00000001412A6D90* g_0000000141F67D08;   // 0x0000000141F67D08
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x00000001412A6D90
void sub_00000001412A6D90()
{
    delete ((Object_00000001412A6D90*)g_0000000141E10498);
    delete g_0000000141F67D08;
}
