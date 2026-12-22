// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};

extern Deletable_0000000140714120* GameClientClosed_default_instance_;   // 0x0000000141DDCD18
extern Deletable_0000000140714120* g_0000000141EF81A0;   // 0x0000000141EF81A0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000140714120* GameClientClosed_ClosingContext_default_instance_;   // 0x0000000141DDCD20
extern Deletable_0000000140714120* g_0000000141EF81A8;   // 0x0000000141EF81A8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000140714120
void sub_0000000140714120()
{
    delete GameClientClosed_default_instance_;
    delete g_0000000141EF81A0;
    delete GameClientClosed_ClosingContext_default_instance_;
    delete g_0000000141EF81A8;
}
