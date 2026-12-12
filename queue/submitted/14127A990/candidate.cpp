struct Descriptor_14127A990;

extern Descriptor_14127A990* g_0000000141E102D8;   // 0x0000000141E102D8
extern void* g_0000000141F67930;   // 0x0000000141F67930

void sub_000000014127A900(void* p1, void* p2);   // 0x000000014127A900
void sub_000000014127AA20();   // 0x000000014127AA20
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_14127A990* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014127A990
void* sub_000000014127A990(void* p1, void* p2)
{
    sub_000000014127A900(p1, p2);
    Descriptor_14127A990* pDescriptor = g_0000000141E102D8;
    if (!pDescriptor)
    {
        sub_000000014127AA20();
        pDescriptor = g_0000000141E102D8;
    }
    void* pName = g_0000000141F67930;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
