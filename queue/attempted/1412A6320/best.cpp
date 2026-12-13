struct Descriptor_1412A6320;

extern Descriptor_1412A6320* g_0000000141E10490;   // 0x0000000141E10490
extern void* g_0000000141F67CE8;   // 0x0000000141F67CE8

void sub_00000001412A6290(void* p1, void* p2);   // 0x00000001412A6290
void sub_00000001412A63B0();   // 0x00000001412A63B0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_1412A6320* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412A6320
void* sub_00000001412A6320(void* p1, void* p2)
{
    sub_00000001412A6290(p1, p2);
    Descriptor_1412A6320* pDescriptor = g_0000000141E10490;
    if (!pDescriptor)
    {
        sub_00000001412A63B0();
        pDescriptor = g_0000000141E10490;
    }
    void* pName = g_0000000141F67CE8;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
