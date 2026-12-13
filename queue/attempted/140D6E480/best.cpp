struct Descriptor_140D6E480
{
    virtual ~Descriptor_140D6E480();
};

extern Descriptor_140D6E480* g_0000000141DEB8A8;   // 0x0000000141DEB8A8
extern void* g_0000000141F64D00;   // 0x0000000141F64D00

void sub_0000000140D6E3F0(void* p1, void* p2);   // 0x0000000140D6E3F0
void sub_0000000140D6E510();   // 0x0000000140D6E510
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_140D6E480* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D6E480
void* sub_0000000140D6E480(void* p1, void* p2)
{
    sub_0000000140D6E3F0(p1, p2);
    Descriptor_140D6E480* pDescriptor = g_0000000141DEB8A8;
    if (!pDescriptor)
    {
        sub_0000000140D6E510();
        pDescriptor = g_0000000141DEB8A8;
    }
    void* pName = g_0000000141F64D00;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
