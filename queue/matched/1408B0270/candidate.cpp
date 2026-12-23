// Calls sub_00000001405A2EB0 with 0x400 on the member at +0x20 of the object Assure returns.

struct sub_00000001408B0270_Object
{
    char unk0x00[0x20];
    char aMember[1];                // +0x20
};

sub_00000001408B0270_Object* Assure();   // 0x00000001405ABD60
struct Vector_1405A2EB0;
void sub_00000001405A2EB0(Vector_1405A2EB0* self,unsigned long long count);   // 0x00000001405A2EB0

// 0x00000001408B0270
void sub_00000001408B0270()
{
    return sub_00000001405A2EB0((Vector_1405A2EB0*)(Assure()->aMember), 0x400);
}
