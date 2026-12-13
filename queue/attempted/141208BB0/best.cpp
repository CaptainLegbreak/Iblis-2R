struct Descriptor_141208BB0;

extern Descriptor_141208BB0* g_0000000141E0FE58;   // 0x0000000141E0FE58
extern void* g_0000000141F66F88;   // 0x0000000141F66F88

void sub_0000000141208B20(void* p1, void* p2);   // 0x0000000141208B20
void sub_0000000141208C40();   // 0x0000000141208C40
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_141208BB0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141208BB0
void* sub_0000000141208BB0(void* p1, void* p2)
{
    sub_0000000141208B20(p1, p2);
    Descriptor_141208BB0* pDescriptor = g_0000000141E0FE58;
    if (!pDescriptor)
    {
        sub_0000000141208C40();
        pDescriptor = g_0000000141E0FE58;
    }
    void* pName = g_0000000141F66F88;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
