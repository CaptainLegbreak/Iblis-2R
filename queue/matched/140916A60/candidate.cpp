struct Ret_140916A60 { int x, y, bValid; };
struct Inner_140916A60 { char pad[0x60]; int x, y; };

struct Obj_140916A60
{
    void* vtbl;
    Inner_140916A60* pInner;
    Ret_140916A60 Get() const;
};

// 0x0000000140916A60
Ret_140916A60 Obj_140916A60::Get() const
{
    Ret_140916A60 r;
    r.x = pInner->x;
    r.y = pInner->y;
    r.bValid = 1;
    return r;
}
