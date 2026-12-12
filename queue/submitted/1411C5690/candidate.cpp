// Returns the global instance, creating it on first use.
void sub_00000001411C52E0();   // 0x00000001411C52E0
extern void* g_0000000141E0FB80;   // 0x0000000141E0FB80

// 0x00000001411C5690
void* sub_00000001411C5690()
{
    if (!g_0000000141E0FB80)
        sub_00000001411C52E0();
    return g_0000000141E0FB80;
}
