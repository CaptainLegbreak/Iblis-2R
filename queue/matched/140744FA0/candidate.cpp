// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140744FA0
{
    virtual ~Deletable_0000000140744FA0();
};

extern Deletable_0000000140744FA0* ChangedInputMethod_default_instance_;   // 0x0000000141DDCE38
extern Deletable_0000000140744FA0* g_0000000141EF84A8;   // 0x0000000141EF84A8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000140744FA0* g_0000000141DDCE40;   // 0x0000000141DDCE40
extern Deletable_0000000140744FA0* g_0000000141EF84B0;   // 0x0000000141EF84B0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000140744FA0
void sub_0000000140744FA0()
{
    delete ChangedInputMethod_default_instance_;
    delete g_0000000141EF84A8;
    delete g_0000000141DDCE40;
    delete g_0000000141EF84B0;
}
