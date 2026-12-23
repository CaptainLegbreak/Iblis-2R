class Object_000000014127A9E0
{
public:
    virtual ~Object_000000014127A9E0();
};
extern void* g_0000000141E102D8;   // 0x0000000141E102D8
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_000000014127A9E0* g_0000000141F67940;   // 0x0000000141F67940
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x000000014127A9E0
void sub_000000014127A9E0()
{
    delete ((Object_000000014127A9E0*)g_0000000141E102D8);
    delete g_0000000141F67940;
}
