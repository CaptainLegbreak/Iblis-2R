struct Descriptor_141270830;

extern Descriptor_141270830* g_0000000141E10270;   // 0x0000000141E10270
extern void* g_0000000141F67850;   // 0x0000000141F67850

void sub_00000001412707A0(void* p1, void* p2);   // 0x00000001412707A0
void sub_00000001412708C0();   // 0x00000001412708C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_141270830* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141270830
void* sub_0000000141270830(void* p1, void* p2)
{
    sub_00000001412707A0(p1, p2);
    Descriptor_141270830* pDescriptor = g_0000000141E10270;
    if (!pDescriptor)
    {
        sub_00000001412708C0();
        pDescriptor = g_0000000141E10270;
    }
    void* pName = g_0000000141F67850;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
