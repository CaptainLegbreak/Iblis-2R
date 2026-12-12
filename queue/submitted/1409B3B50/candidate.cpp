struct Obj_1409B3B50 { char pad[0x58]; int n58; char pad2[0x110 - 0x5c]; int n110; };

// 0x00000001409B3B50
bool sub_00000001409B3B50(const Obj_1409B3B50* a, const Obj_1409B3B50* b)
{
    return a->n58 == b->n58 && a->n110 == b->n110;
}
