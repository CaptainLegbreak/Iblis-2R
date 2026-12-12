// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014151ADC0
{
    virtual ~Deletable_000000014151ADC0();
};

extern Deletable_000000014151ADC0* g_0000000141E11358;   // 0x0000000141E11358
extern Deletable_000000014151ADC0* g_0000000141E11368;   // 0x0000000141E11368
extern Deletable_000000014151ADC0* g_0000000141E11360;   // 0x0000000141E11360

// 0x000000014151ADC0
void sub_000000014151ADC0()
{
    delete g_0000000141E11358;
    delete g_0000000141E11368;
    delete g_0000000141E11360;
}
