struct Pool_1405A6120;
struct Registry_1405A6120
{
    Pool_1405A6120& Assure();   // 0x00000001405A6120
};

struct Visitor_000000014088FAE0
{
    struct Owner_000000014088FAE0* pOwner;
    void** ppTarget;
};

void sub_00000001408C2010(void** ppRange, Visitor_000000014088FAE0* pVisitor);   // 0x00000001408C2010

struct Owner_000000014088FAE0
{
    void* pSource;     // 0x00
    void* pUnknown;    // 0x08
    void* pTarget;     // 0x10
};

// 0x000000014088FAE0
void sub_000000014088FAE0(Owner_000000014088FAE0* pOwner)
{
    void* pTarget = pOwner->pTarget;
    void* pRange = (&((Registry_1405A6120*)(pOwner->pSource))->Assure());
    Visitor_000000014088FAE0 visitor = { pOwner, &pTarget };
    sub_00000001408C2010(&pRange, &visitor);
}
