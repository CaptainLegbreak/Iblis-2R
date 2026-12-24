// The process's processor description, filled on first use (thread-safe static).
struct ProcessorInfo_140AB6BD0
{
    unsigned int a00[2];                    // 0x00
    unsigned int nProcessors;               // 0x08
    unsigned int unk0x0C;
    unsigned long long unk0x10;             // 0x10
    unsigned int unk0x18;                   // 0x18
    unsigned int unk0x1C;                   // 0x1C
    unsigned char nFlags20;                 // 0x20
    char unk0x21[0x2B - 0x21];
    unsigned char unk0x2B;                  // 0x2B
    char unk0x2C[0x6B - 0x2C];
    unsigned char unk0x6B;                  // 0x6B
    char unk0x6C[0xC0 - 0x6C];
};

void sub_0000000140B4EAA0(ProcessorInfo_140AB6BD0* pInfo);   // 0x0000000140B4EAA0
void sub_0000000140B4EFA0(ProcessorInfo_140AB6BD0* pInfo);   // 0x0000000140B4EFA0
void sub_0000000140B4F230(ProcessorInfo_140AB6BD0* pInfo);   // 0x0000000140B4F230

inline ProcessorInfo_140AB6BD0 MakeProcessorInfo_140B4F480()
{
    ProcessorInfo_140AB6BD0 tInfo = {};
    tInfo.unk0x18 = 1;
    tInfo.unk0x1C = 2;
    tInfo.a00[0] = 1;
    tInfo.a00[1] = 1;
    tInfo.nProcessors = 1;
    tInfo.unk0x2B = 0x3F;
    tInfo.unk0x6B = 0x3F;
    tInfo.unk0x10 = 0;
    sub_0000000140B4EAA0(&tInfo);
    tInfo.nFlags20 |= 1;
    sub_0000000140B4EFA0(&tInfo);
    sub_0000000140B4F230(&tInfo);
    return tInfo;
}

// 0x0000000140B4F480
ProcessorInfo_140AB6BD0* sub_0000000140B4F480()
{
    static ProcessorInfo_140AB6BD0 s_tInfo = MakeProcessorInfo_140B4F480();
    return &s_tInfo;
}
