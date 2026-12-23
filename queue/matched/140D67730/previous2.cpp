// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140D67730
{
    virtual ~Deletable_0000000140D67730();
};

extern Deletable_0000000140D67730* CompletedRespec_default_instance_;   // 0x0000000141DEB878
extern Deletable_0000000140D67730* g_0000000141F64C60;   // 0x0000000141F64C60
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000140D67730* CompletedRespec_RespecDetails_default_instance_;   // 0x0000000141DEB870
extern Deletable_0000000140D67730* g_0000000141F64C80;   // 0x0000000141F64C80
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000140D67730
void sub_0000000140D67730()
{
    delete CompletedRespec_default_instance_;
    delete g_0000000141F64C60;
    delete CompletedRespec_RespecDetails_default_instance_;
    delete g_0000000141F64C80;
}
