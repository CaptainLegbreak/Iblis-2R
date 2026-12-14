struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];
    InlineString16();   // 0x000000014005EF60
};
void* sub_0000000140666EE0(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140666EE0
extern void* g_000000014173EAC0[];   // 0x000000014173EAC0
struct Base_14066E350
{
    void** pVTable;                 // 0x000
    char pad008[0x48];
    short w50;                      // 0x050
    char pad052[0x36];
    Base_14066E350(void* pArg1, void* pArg2) { sub_0000000140666EE0(this, pArg1, pArg2); }
};
struct Object_14066E350 : Base_14066E350
{
    int n88 = 0;                    // 0x088
    short w8C = 0;                  // 0x08C
    InlineString16 aStrings[5];     // 0x090
    int n158 = 0;                   // 0x158
    void* p160 = nullptr;           // 0x160
    Object_14066E350(void* pArg1, void* pArg2);
};
// 0x000000014066E350
Object_14066E350::Object_14066E350(void* pArg1, void* pArg2)
    : Base_14066E350(pArg1, pArg2)
{
    pVTable = g_000000014173EAC0;
    w50 = 0;
}
