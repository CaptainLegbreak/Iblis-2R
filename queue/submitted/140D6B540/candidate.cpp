struct Descriptor_140D6B540
{
    virtual ~Descriptor_140D6B540();
};

extern Descriptor_140D6B540* g_0000000141DEB890;   // 0x0000000141DEB890
extern void* g_0000000141F64CB0;   // 0x0000000141F64CB0

void sub_0000000140D6B4B0(void* p1, void* p2);   // 0x0000000140D6B4B0
void sub_0000000140D6B5D0();   // 0x0000000140D6B5D0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_140D6B540* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D6B540
void* sub_0000000140D6B540(void* p1, void* p2)
{
    sub_0000000140D6B4B0(p1, p2);
    Descriptor_140D6B540* pDescriptor = g_0000000141DEB890;
    if (!pDescriptor)
    {
        sub_0000000140D6B5D0();
        pDescriptor = g_0000000141DEB890;
    }
    void* pName = g_0000000141F64CB0;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
