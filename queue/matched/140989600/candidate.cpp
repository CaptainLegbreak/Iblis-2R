struct Ret_140989600 { int x, y, bValid; };
struct Inner_140989600 { char pad[0x60]; int x, y; };

struct Obj_140989600
{
    void* vtbl;
    Inner_140989600* pInner;
    Ret_140989600 Get() const;
};

// 0x0000000140989600
Ret_140989600 Obj_140989600::Get() const
{
    Ret_140989600 r;
    r.x = pInner->x;
    r.y = pInner->y;
    r.bValid = 1;
    return r;
}
