struct Descriptor_140D70340
{
    virtual ~Descriptor_140D70340();
};

extern Descriptor_140D70340* g_0000000141DEB8B8;   // 0x0000000141DEB8B8
extern void* g_0000000141F64D38;   // 0x0000000141F64D38

void sub_0000000140D702B0(void* p1, void* p2);   // 0x0000000140D702B0
void sub_0000000140D703D0();   // 0x0000000140D703D0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_140D70340* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D70340
void* sub_0000000140D70340(void* p1, void* p2)
{
    sub_0000000140D702B0(p1, p2);
    Descriptor_140D70340* pDescriptor = g_0000000141DEB8B8;
    if (!pDescriptor)
    {
        sub_0000000140D703D0();
        pDescriptor = g_0000000141DEB8B8;
    }
    void* pName = g_0000000141F64D38;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
