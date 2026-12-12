struct Descriptor_140D665C0
{
    virtual ~Descriptor_140D665C0();
};

extern Descriptor_140D665C0* g_0000000141DEB868;   // 0x0000000141DEB868
extern void* g_0000000141F64C58;   // 0x0000000141F64C58

void sub_0000000140D66530(void* p1, void* p2);   // 0x0000000140D66530
void sub_0000000140D66650();   // 0x0000000140D66650
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_140D665C0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D665C0
void* sub_0000000140D665C0(void* p1, void* p2)
{
    sub_0000000140D66530(p1, p2);
    Descriptor_140D665C0* pDescriptor = g_0000000141DEB868;
    if (!pDescriptor)
    {
        sub_0000000140D66650();
        pDescriptor = g_0000000141DEB868;
    }
    void* pName = g_0000000141F64C58;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
