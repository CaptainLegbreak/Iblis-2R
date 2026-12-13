class Object_0000000141526320
{
public:
    virtual ~Object_0000000141526320();
};
extern Object_0000000141526320* g_0000000141E113A8;   // 0x0000000141E113A8
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_0000000141526320* g_0000000141E113B0;   // 0x0000000141E113B0
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x0000000141526320
void sub_0000000141526320()
{
    delete g_0000000141E113A8;
    delete g_0000000141E113B0;
}
