struct VBase_1410B6920 { virtual ~VBase_1410B6920(); };
struct Member_1410B6920 : virtual VBase_1410B6920 { ~Member_1410B6920(); };
struct Obj_1410B6920 { char pad[0x10]; Member_1410B6920 m; };

// 0x00000001410B6920
void sub_00000001410B6920(Obj_1410B6920* p)
{
    Member_1410B6920* m = &p->m;
    m->~Member_1410B6920();
}
