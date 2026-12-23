class Holder
{
public:
    virtual ~Holder();
};
extern Holder* g_0000000141E10270;   // 0x0000000141E10270
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Holder* g_0000000141F67858;   // 0x0000000141F67858
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x0000000141270880
void sub_0000000141270880()
{
    delete g_0000000141E10270;
    delete g_0000000141F67858;
}
