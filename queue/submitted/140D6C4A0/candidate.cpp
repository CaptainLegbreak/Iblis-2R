struct Descriptor_140D6C4A0
{
    virtual ~Descriptor_140D6C4A0();
};

extern Descriptor_140D6C4A0* g_0000000141DEB898;   // 0x0000000141DEB898
extern void* g_0000000141F64CD0;   // 0x0000000141F64CD0

void sub_0000000140D6C410(void* p1, void* p2);   // 0x0000000140D6C410
void sub_0000000140D6C530();   // 0x0000000140D6C530
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_140D6C4A0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D6C4A0
void* sub_0000000140D6C4A0(void* p1, void* p2)
{
    sub_0000000140D6C410(p1, p2);
    Descriptor_140D6C4A0* pDescriptor = g_0000000141DEB898;
    if (!pDescriptor)
    {
        sub_0000000140D6C530();
        pDescriptor = g_0000000141DEB898;
    }
    void* pName = g_0000000141F64CD0;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
