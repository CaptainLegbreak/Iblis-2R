class Object_00000001412B6780
{
public:
    virtual ~Object_00000001412B6780();
};
extern void* g_0000000141E104F8;   // 0x0000000141E104F8
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_00000001412B6780* g_0000000141F67E00;   // 0x0000000141F67E00
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x00000001412B6780
void sub_00000001412B6780()
{
    delete ((Object_00000001412B6780*)g_0000000141E104F8);
    delete g_0000000141F67E00;
}
