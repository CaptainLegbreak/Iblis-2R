// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412A8600
{
    virtual ~Deletable_00000001412A8600();
};

extern Deletable_00000001412A8600* EmbedImage_default_instance_;   // 0x0000000141E104B0
extern Deletable_00000001412A8600* g_0000000141F67D48;   // 0x0000000141F67D48
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412A8600* Provider_default_instance_;   // 0x0000000141E104A8
extern Deletable_00000001412A8600* g_0000000141F67D40;   // 0x0000000141F67D40
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412A8600* EmbedHTML_default_instance_;   // 0x0000000141E104B8
extern Deletable_00000001412A8600* g_0000000141F67D28;   // 0x0000000141F67D28
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412A8600* EmbedInfo_default_instance_;   // 0x0000000141E104A0
extern Deletable_00000001412A8600* g_0000000141F67D50;   // 0x0000000141F67D50
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001412A8600
void sub_00000001412A8600()
{
    delete EmbedImage_default_instance_;
    delete g_0000000141F67D48;
    delete Provider_default_instance_;
    delete g_0000000141F67D40;
    delete EmbedHTML_default_instance_;
    delete g_0000000141F67D28;
    delete EmbedInfo_default_instance_;
    delete g_0000000141F67D50;
}
