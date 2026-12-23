class Object_00000001413FEA40
{
public:
    virtual ~Object_00000001413FEA40();
};
extern Object_00000001413FEA40* g_0000000141E10898;   // 0x0000000141E10898
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_00000001413FEA40* g_0000000141E108A0;   // 0x0000000141E108A0
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x00000001413FEA40
void sub_00000001413FEA40()
{
    delete g_0000000141E10898;
    delete g_0000000141E108A0;
}
