struct Descriptor_14124F7F0;

extern Descriptor_14124F7F0* g_0000000141E10120;   // 0x0000000141E10120
extern void* g_0000000141F67568;   // 0x0000000141F67568

void sub_000000014124F760(void* p1, void* p2);   // 0x000000014124F760
void sub_000000014124F880();   // 0x000000014124F880
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Descriptor_14124F7F0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014124F7F0
void* sub_000000014124F7F0(void* p1, void* p2)
{
    sub_000000014124F760(p1, p2);
    Descriptor_14124F7F0* pDescriptor = g_0000000141E10120;
    if (!pDescriptor)
    {
        sub_000000014124F880();
        pDescriptor = g_0000000141E10120;
    }
    void* pName = g_0000000141F67568;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
