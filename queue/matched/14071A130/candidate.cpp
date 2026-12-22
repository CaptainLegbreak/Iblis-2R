// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014071A130
{
    virtual ~Deletable_000000014071A130();
};

extern Deletable_000000014071A130* GameClientOpened_default_instance_;   // 0x0000000141DDCD38
extern Deletable_000000014071A130* g_0000000141EF81F0;   // 0x0000000141EF81F0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014071A130* g_0000000141DDCD30;   // 0x0000000141DDCD30
extern Deletable_000000014071A130* g_0000000141EF81E0;   // 0x0000000141EF81E0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x000000014071A130
void sub_000000014071A130()
{
    delete GameClientOpened_default_instance_;
    delete g_0000000141EF81F0;
    delete g_0000000141DDCD30;
    delete g_0000000141EF81E0;
}
