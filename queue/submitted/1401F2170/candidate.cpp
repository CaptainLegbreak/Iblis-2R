struct Vec2
{
    float x, y;
};
struct Vec3
{
    float x, y, z;
};

#pragma pack(push, 4)
struct Widget_140666EE0
{
    virtual void Slot0();
    char aBase[0x80];                       // 0x008

    Widget_140666EE0(void* pFirst, void* pSecond);   // 0x0000000140666EE0
};

struct Owner_1401F2170 : Widget_140666EE0
{
    Vec3 tPosition;                         // 0x088
    Vec3 tSize;                             // 0x094
    Vec3 tScale;                            // 0x0A0
    Vec3 tAC;                               // 0x0AC
    Vec2 tB8;                               // 0x0B8
    unsigned long long nC0;                 // 0x0C0
    unsigned long long nC8;                 // 0x0C8
    unsigned long long nD0;                 // 0x0D0
    unsigned long long nD8;                 // 0x0D8
    unsigned long long nE0;                 // 0x0E0
    unsigned short nE8;                     // 0x0E8
    unsigned short nUnkEA;                  // 0x0EA
    float aExtra[6];                        // 0x0EC

    void Slot0() override;                  // 0x00000001401C8970
    Owner_1401F2170(void* pFirst, void* pSecond);
};
#pragma pack(pop)

// 0x00000001401F2170
Owner_1401F2170::Owner_1401F2170(void* pFirst, void* pSecond)
    : Widget_140666EE0(pFirst, pSecond), tPosition{ 0, 0, 0 }, tSize{ 1, 0, 1 }, tScale{ 1, 1, 0 }, tAC{ 0, 0, 0 }, tB8{ 0, 0 },
      nC0(0), nC8(0), nD0(0), nD8(0), nE0(0), nE8(0), aExtra{}
{
}
