struct Descriptor_140D6F3E0
{
    virtual ~Descriptor_140D6F3E0();
};

extern Descriptor_140D6F3E0* g_0000000141DEB8B0;   // 0x0000000141DEB8B0
extern void* g_0000000141F64D18;   // 0x0000000141F64D18

void sub_0000000140D6F350(void* p1, void* p2);   // 0x0000000140D6F350
void sub_0000000140D6F470();   // 0x0000000140D6F470
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_140D6F3E0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D6F3E0
void* sub_0000000140D6F3E0(void* p1, void* p2)
{
    sub_0000000140D6F350(p1, p2);
    Descriptor_140D6F3E0* pDescriptor = g_0000000141DEB8B0;
    if (!pDescriptor)
    {
        sub_0000000140D6F470();
        pDescriptor = g_0000000141DEB8B0;
    }
    void* pName = g_0000000141F64D18;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
