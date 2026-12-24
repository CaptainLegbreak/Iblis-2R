struct Obj_140940F00 { char pad[0x58]; int n58; char pad2[0x110 - 0x5c]; int n110; };

// 0x0000000140940F00
bool sub_0000000140940F00(const Obj_140940F00* a, const Obj_140940F00* b)
{
    return a->n58 == b->n58 && a->n110 == b->n110;
}
