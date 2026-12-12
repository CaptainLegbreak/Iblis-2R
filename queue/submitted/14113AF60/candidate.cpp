struct VBase_14113AF60 { virtual ~VBase_14113AF60(); };
struct Member_14113AF60 : virtual VBase_14113AF60 { ~Member_14113AF60(); };
struct Obj_14113AF60 { char pad[0x10]; Member_14113AF60 m; };

// 0x000000014113AF60
void sub_000000014113AF60(Obj_14113AF60* p)
{
    Member_14113AF60* m = &p->m;
    m->~Member_14113AF60();
}
