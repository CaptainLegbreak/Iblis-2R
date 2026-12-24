struct Pool_1405377F0;
struct Registry_1405377F0
{
    Pool_1405377F0& Assure();   // 0x00000001405377F0
};

struct Visitor_000000014081E6E0
{
    struct Owner_000000014081E6E0* pOwner;
    void** ppTarget;
};

void sub_0000000140850B10(void** ppRange, Visitor_000000014081E6E0* pVisitor);   // 0x0000000140850B10

struct Owner_000000014081E6E0
{
    void* pSource;     // 0x00
    void* pUnknown;    // 0x08
    void* pTarget;     // 0x10
};

// 0x000000014081E6E0
void sub_000000014081E6E0(Owner_000000014081E6E0* pOwner)
{
    void* pTarget = pOwner->pTarget;
    void* pRange = (&((Registry_1405377F0*)(pOwner->pSource))->Assure());
    Visitor_000000014081E6E0 visitor = { pOwner, &pTarget };
    sub_0000000140850B10(&pRange, &visitor);
}
