struct Target { char pad[0x28]; int x; int y; };
struct Source { int nType; int pad4; void* p8; Target* pTarget; };
struct Point { int x; int pad4; int y; };

// 0x000000014012F5E0
int sub_000000014012F5E0(Source* s, const Point* p)
{
    if (s && p && s->nType == 3)
    {
        Target* t = s->pTarget;
        if (t)
        {
            t->x = p->x;
            t->y = p->y;
        }
    }
    return 1;
}
