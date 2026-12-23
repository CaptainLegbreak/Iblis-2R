class Object_0000000140754380
{
public:
    virtual ~Object_0000000140754380();
};
extern void* g_0000000141DDCE90;   // 0x0000000141DDCE90
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_0000000140754380* g_0000000141EF85A8;   // 0x0000000141EF85A8
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x0000000140754380
void sub_0000000140754380()
{
    delete ((Object_0000000140754380*)g_0000000141DDCE90);
    delete g_0000000141EF85A8;
}
