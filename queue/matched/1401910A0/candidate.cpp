// Resets a global table: clears two header pointers and a flag, then empties both slots (no id, counters cleared) and
// re-initialises each slot's buffer with room for 100 entries.
struct Array_140150620
{
    void* pData;            // 0x00
    void* pEnd;             // 0x08
    void* pCapacity;        // 0x10
};

void sub_0000000140150620(Array_140150620* pThis,unsigned long long nRequired);   // 0x0000000140150620

struct Slot_1401910A0
{
    int nId;                    // 0x00
    int nCount;                 // 0x04
    int nTotal;                 // 0x08
    int nPad0C;                 // 0x0C
    Array_140150620 tBuffer;   // 0x10
};

extern void* g_0000000141E14910;   // 0x0000000141E14910
extern void* g_0000000141E14918;   // 0x0000000141E14918
extern Slot_1401910A0 g_0000000141E14920[2];   // 0x0000000141E14920
extern bool g_0000000141E14970;   // 0x0000000141E14970

// 0x00000001401910A0
void sub_00000001401910A0()
{
    g_0000000141E14920[0].nId = -1;
    g_0000000141E14910 = nullptr;
    g_0000000141E14918 = nullptr;
    g_0000000141E14970 = false;
    g_0000000141E14920[0].nCount = 0;
    g_0000000141E14920[0].nTotal = 0;
    g_0000000141E14920[0].tBuffer.pEnd = nullptr;
    sub_0000000140150620(&g_0000000141E14920[0].tBuffer, 100);
    g_0000000141E14920[1].nId = -1;
    g_0000000141E14920[1].nCount = 0;
    g_0000000141E14920[1].nTotal = 0;
    g_0000000141E14920[1].tBuffer.pEnd = nullptr;
    sub_0000000140150620(&g_0000000141E14920[1].tBuffer, 100);
}
