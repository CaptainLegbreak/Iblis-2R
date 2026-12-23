struct Pool_14058D160;
struct Registry_14058D160
{
    Pool_14058D160& Assure();   // 0x000000014058D160
};

struct Visitor_0000000140890400
{
    struct Owner_0000000140890400* pOwner;
    void** ppTarget;
};

void sub_00000001408C22C0(void** ppRange, Visitor_0000000140890400* pVisitor);   // 0x00000001408C22C0

struct Owner_0000000140890400
{
    void* pSource;     // 0x00
    void* pUnknown;    // 0x08
    void* pTarget;     // 0x10
};

// 0x0000000140890400
void sub_0000000140890400(Owner_0000000140890400* pOwner)
{
    void* pTarget = pOwner->pTarget;
    void* pRange = (&((Registry_14058D160*)(pOwner->pSource))->Assure());
    Visitor_0000000140890400 visitor = { pOwner, &pTarget };
    sub_00000001408C22C0(&pRange, &visitor);
}
