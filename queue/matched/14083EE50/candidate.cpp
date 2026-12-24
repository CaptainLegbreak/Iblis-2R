// Calls sub_0000000140534580 with 0x400 on the member at +0x20 of the object Assure returns.

struct sub_000000014083EE50_Object
{
    char unk0x00[0x20];
    char aMember[1];                // +0x20
};

sub_000000014083EE50_Object* Assure();   // 0x000000014053AD70
struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* self,unsigned long long count);   // 0x0000000140534580

// 0x000000014083EE50
void sub_000000014083EE50()
{
    return sub_0000000140534580((Vector_140534580*)(Assure()->aMember), 0x400);
}
