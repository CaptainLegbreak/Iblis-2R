class IProvider
{
public:
    virtual ~IProvider();
};
extern IProvider* g_0000000141D221B0;   // 0x0000000141D221B0
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern IProvider* g_0000000141D221A8;   // 0x0000000141D221A8

// 0x0000000141499F30
void sub_0000000141499F30()
{
    delete g_0000000141D221B0;
    delete g_0000000141D221A8;
}
