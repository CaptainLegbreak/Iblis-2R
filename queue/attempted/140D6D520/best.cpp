struct Descriptor_140D6D520
{
    virtual ~Descriptor_140D6D520();
};

extern Descriptor_140D6D520* g_0000000141DEB8A0;   // 0x0000000141DEB8A0
extern void* g_0000000141F64CE8;   // 0x0000000141F64CE8

void sub_0000000140D6D490(void* p1, void* p2);   // 0x0000000140D6D490
void sub_0000000140D6D5B0();   // 0x0000000140D6D5B0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_140D6D520* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D6D520
void* sub_0000000140D6D520(void* p1, void* p2)
{
    sub_0000000140D6D490(p1, p2);
    Descriptor_140D6D520* pDescriptor = g_0000000141DEB8A0;
    if (!pDescriptor)
    {
        sub_0000000140D6D5B0();
        pDescriptor = g_0000000141DEB8A0;
    }
    void* pName = g_0000000141F64CE8;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
