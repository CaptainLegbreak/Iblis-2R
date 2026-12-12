class Object_00000001413E4010
{
public:
    virtual ~Object_00000001413E4010();
};
extern Object_00000001413E4010* g_0000000141E10798;   // 0x0000000141E10798
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_00000001413E4010* g_0000000141E107A0;   // 0x0000000141E107A0
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x00000001413E4010
void sub_00000001413E4010()
{
    delete g_0000000141E10798;
    delete g_0000000141E107A0;
}
