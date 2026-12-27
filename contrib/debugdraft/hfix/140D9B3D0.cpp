// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

struct Object_140D9B3D0;
struct Object_140D9B3D0_1;
struct Object_140D9B3D0_1
{
    char _unk0x00[0x10];
    void* p10;                              // 0x10
};
struct Object_140D9B3D0
{
    char _unk0x00[0x21D8];
    Object_140D9B3D0_1* p21E0;              // 0x21D8
};

int sub_0000000140D9B350(void*);   // 0x0000000140D9B350

// 0x0000000140D9B3D0
void* sub_0000000140D9B3D0(Object_140D9B3D0* pArg1)
{
    Object_140D9B3D0* pLocal1 = pArg1;
    if (!sub_0000000140D9B350(pLocal1))
        return nullptr;
    Object_140D9B3D0_1* pLocal2 = pLocal1->p21E0;
    return pLocal2->p10;
}
