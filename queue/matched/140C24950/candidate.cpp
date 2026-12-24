struct Rec { char pad[0x58]; void* p58; char pad2[8]; void* p68; };
struct Obj { void* p0; void* p8; Rec* rec; };
typedef void (*Hook)(Rec* r);
extern Hook g_0000000141E69BD0;   // 0x0000000141E69BD0

// 0x0000000140C24950
void sub_0000000140C24950(Obj* o)
{
    Hook h = g_0000000141E69BD0;
    Rec* r = o->rec;
    if (h)
        h(r);
    r->p58 = 0;
    r->p68 = 0;
}
