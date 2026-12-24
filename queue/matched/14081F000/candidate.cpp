struct Pool_14051E790;
struct Registry_14051E790
{
    Pool_14051E790& Assure();   // 0x000000014051E790
};

struct Visitor_000000014081F000
{
    struct Owner_000000014081F000* pOwner;
    void** ppTarget;
};

void sub_0000000140850DC0(void** ppRange, Visitor_000000014081F000* pVisitor);   // 0x0000000140850DC0

struct Owner_000000014081F000
{
    void* pSource;     // 0x00
    void* pUnknown;    // 0x08
    void* pTarget;     // 0x10
};

// 0x000000014081F000
void sub_000000014081F000(Owner_000000014081F000* pOwner)
{
    void* pTarget = pOwner->pTarget;
    void* pRange = (&((Registry_14051E790*)(pOwner->pSource))->Assure());
    Visitor_000000014081F000 visitor = { pOwner, &pTarget };
    sub_0000000140850DC0(&pRange, &visitor);
}
