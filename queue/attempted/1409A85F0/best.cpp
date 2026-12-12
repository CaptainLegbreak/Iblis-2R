#pragma pack(push, 4)
struct Result
{
    int nType;
    union { long long q; char a; };
    union { short w; char c; };
};
#pragma pack(pop)
struct Part { char pad[0x6C]; char c6c; };
struct Obj { void* p0; void* p8; Part* p10; void* p18; Part* p20; };

// 0x00000001409A85F0
Result* sub_00000001409A85F0(const Obj* o, Result* r)
{
    r->nType = 1; r->q = 0; r->w = 0; r->a = o->p10->c6c; r->c = o->p20->c6c;
    return r;
}
