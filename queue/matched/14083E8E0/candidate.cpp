struct D2Owner14083E8E0Strc
{
    char pad0x00[0x20];
    char aMember[8];                    // 0x20
};

D2Owner14083E8E0Strc* Assure();   // 0x00000001404C8310
struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* self,unsigned long long count);   // 0x0000000140534580

// 0x000000014083E8E0
void sub_000000014083E8E0()
{
    sub_0000000140534580((Vector_140534580*)(Assure()->aMember), 0x100);
}
