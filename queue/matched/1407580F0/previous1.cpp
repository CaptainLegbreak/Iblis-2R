// Deletes the two objects held in a pair of globals through their virtual destructors.
struct Deletable_1407580F0
{
    virtual ~Deletable_1407580F0();
};
extern void* g_0000000141DDCEB0;   // 0x0000000141DDCEB0
extern void* g_0000000141EF8610;   // 0x0000000141EF8610

// 0x00000001407580F0
void sub_00000001407580F0()
{
    delete static_cast<Deletable_1407580F0*>(g_0000000141DDCEB0);
    delete static_cast<Deletable_1407580F0*>(g_0000000141EF8610);
}
