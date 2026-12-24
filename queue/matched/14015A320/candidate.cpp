// Resets a global table: clears two header pointers and a flag, then empties both slots (no id, counters cleared) and
// re-initialises each slot's buffer with room for 100 entries.
struct Array_1401254E0
{
    void* pData;            // 0x00
    void* pEnd;             // 0x08
    void* pCapacity;        // 0x10
};

void sub_00000001401254E0(Array_1401254E0* pThis,unsigned long long nRequired);   // 0x00000001401254E0

struct Slot_14015A320
{
    int nId;                    // 0x00
    int nCount;                 // 0x04
    int nTotal;                 // 0x08
    int nPad0C;                 // 0x0C
    Array_1401254E0 tBuffer;   // 0x10
};

extern void* g_0000000141D25690;   // 0x0000000141D25690
extern void* g_0000000141D25698;   // 0x0000000141D25698
extern Slot_14015A320 g_0000000141D256A0[2];   // 0x0000000141D256A0
extern bool g_0000000141D256F0;   // 0x0000000141D256F0

// 0x000000014015A320
void sub_000000014015A320()
{
    g_0000000141D256A0[0].nId = -1;
    g_0000000141D25690 = nullptr;
    g_0000000141D25698 = nullptr;
    g_0000000141D256F0 = false;
    g_0000000141D256A0[0].nCount = 0;
    g_0000000141D256A0[0].nTotal = 0;
    g_0000000141D256A0[0].tBuffer.pEnd = nullptr;
    sub_00000001401254E0(&g_0000000141D256A0[0].tBuffer, 100);
    g_0000000141D256A0[1].nId = -1;
    g_0000000141D256A0[1].nCount = 0;
    g_0000000141D256A0[1].nTotal = 0;
    g_0000000141D256A0[1].tBuffer.pEnd = nullptr;
    sub_00000001401254E0(&g_0000000141D256A0[1].tBuffer, 100);
}
