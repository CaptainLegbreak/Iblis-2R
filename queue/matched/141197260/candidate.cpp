// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141197260
{
    virtual ~Deletable_0000000141197260();
};

extern Deletable_0000000141197260* Variant_default_instance_;   // 0x0000000141E0F990
extern Deletable_0000000141197260* g_0000000141F66550;   // 0x0000000141F66550
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141197260* Attribute_default_instance_;   // 0x0000000141E0F988
extern Deletable_0000000141197260* g_0000000141F66540;   // 0x0000000141F66540
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141197260* g_0000000141E0F980;   // 0x0000000141E0F980
extern Deletable_0000000141197260* g_0000000141F66538;   // 0x0000000141F66538
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000141197260
void sub_0000000141197260()
{
    delete Variant_default_instance_;
    delete g_0000000141F66550;
    delete Attribute_default_instance_;
    delete g_0000000141F66540;
    delete g_0000000141E0F980;
    delete g_0000000141F66538;
}
