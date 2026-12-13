struct Stats { char pad[0x28]; int nValue; int nChanges; };
struct Inner { char pad[0x248]; Stats* stats; };
struct Obj { char pad[0x5C]; int nValue; char pad2[0x4B8 - 0x60]; Inner* inner; };

// 0x0000000140DE7EB0
int sub_0000000140DE7EB0(Obj* o, int n)
{
    o->nValue = n;
    if (o->inner)
    {
        o->inner->stats->nValue = n;
        o->inner->stats->nChanges++;
    }
    return 0;
}
