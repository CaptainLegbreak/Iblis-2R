// Deletes the two objects held in a pair of globals through their virtual destructors.
struct Deletable_140756010
{
    virtual ~Deletable_140756010();
};
extern void* g_0000000141DDCEA0;   // 0x0000000141DDCEA0
extern void* g_0000000141EF85E0;   // 0x0000000141EF85E0

// 0x0000000140756010
void sub_0000000140756010()
{
    delete static_cast<Deletable_140756010*>(g_0000000141DDCEA0);
    delete static_cast<Deletable_140756010*>(g_0000000141EF85E0);
}
