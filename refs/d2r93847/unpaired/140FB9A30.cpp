// Clears the global buffer 0x1435461C0 (pointer; size 0x1435461C8; capacity 0x1435461D0): the size goes to 0 and,
// unless the capacity's sign bit marks a buffer it does not own, the memory is freed (0x140F6F0C0) and the pointer
// cleared.

extern void* g_00000001435461C0;   // 0x00000001435461C0
extern unsigned long long g_00000001435461C8;   // 0x00000001435461C8
extern long long g_00000001435461D0;   // 0x00000001435461D0
void sub_0000000140F6F0C0(void* pData);   // 0x0000000140F6F0C0

// 0x0000000140FB9A30
void sub_0000000140FB9A30()
{
    g_00000001435461C8 = 0;
    if (g_00000001435461D0 >= 0)
    {
        sub_0000000140F6F0C0(g_00000001435461C0);
        g_00000001435461C0 = nullptr;
    }
}
