struct D2Owner1408B0050Strc
{
    char pad0x00[0x20];
    char aMember[8];                    // 0x20
};

D2Owner1408B0050Strc* Assure();   // 0x00000001405AE390
struct Vector_14053E030;
void sub_00000001405A2EB0(Vector_14053E030* self,unsigned long long count);   // 0x00000001405A2EB0

// 0x00000001408B0050
void sub_00000001408B0050()
{
    sub_00000001405A2EB0((Vector_14053E030*)(Assure()->aMember), 0x100);
}
