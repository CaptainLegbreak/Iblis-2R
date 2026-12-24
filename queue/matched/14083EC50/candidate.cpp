struct D2Owner14083EC50Strc
{
    char pad0x00[0x20];
    char aMember[8];                    // 0x20
};

D2Owner14083EC50Strc* Assure();   // 0x000000014053FA60
struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* self,unsigned long long count);   // 0x0000000140534580

// 0x000000014083EC50
void sub_000000014083EC50()
{
    sub_0000000140534580((Vector_140534580*)(Assure()->aMember), 0x100);
}
