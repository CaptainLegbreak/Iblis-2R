// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

struct Object_140D9B790;
struct Object_140D9B790_1;
struct Object_140D9B790_2;
struct Object_140D9B790_3;
struct Object_140D9B790_3
{
    char _unk0x00[0x18];
    Object_140D9B790_3* p18;                // 0x18
};
struct Object_140D9B790_2
{
    char _unk0x00[0x310];
    Object_140D9B790_2* p310;               // 0x310
};
struct Object_140D9B790_1
{
    char _unk0x00[0x21D8];
    Object_140D9B790* p21E0;                // 0x21D8
};
struct Object_140D9B790
{
    Object_140D9B790_2* p00;                // 0x00
    char _unk0x08[0x8];
    void* p10;                              // 0x10
    Object_140D9B790_3* p18;                // 0x18
};

void sub_00000001409A5450(void*);   // 0x00000001409A5450
void sub_0000000140DA4E50(void*, void*);   // 0x0000000140DA4E50
void sub_0000000140DA4EE0(void*, void*);   // 0x0000000140DA4EE0
void sub_0000000140DA4F70(void*, void*);   // 0x0000000140DA4F70
void* sub_0000000141A00380();   // 0x0000000141A00380

// 0x0000000140D9B790
void sub_0000000140D9B790(Object_140D9B790_1* pArg1)
{
    Object_140D9B790* pLocal1 = pArg1->p21E0;
    if (pLocal1)
    {
        Object_140D9B790_2* pLocal2 = pLocal1->p00;
        while (pLocal2)
        {
            Object_140D9B790_2* pLocal3 = pLocal2->p310;
            void* pLocal4 = sub_0000000141A00380();
            sub_0000000140DA4EE0(pLocal4, pLocal2);
            pLocal2 = pLocal3;
        }
        Object_140D9B790_3* pLocal5 = pLocal1->p18;
        while (pLocal5)
        {
            Object_140D9B790_3* pLocal6 = pLocal5->p18;
            void* pLocal7 = sub_0000000141A00380();
            sub_0000000140DA4F70(pLocal7, pLocal5);
            pLocal5 = pLocal6;
        }
        sub_00000001409A5450(pLocal1->p10);
        void* pLocal8 = sub_0000000141A00380();
        sub_0000000140DA4E50(pLocal8, pLocal1);
    }
}
