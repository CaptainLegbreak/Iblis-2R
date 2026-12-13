class Owner_140628350;

struct Visitor_140628350
{
    Owner_140628350* pOwner;        // 0x00
    void** ppList;                  // 0x08
    Owner_140628350** ppSelf;       // 0x10
};

struct Range_140628350
{
    void* pFirst;                   // 0x00

    void sub_000000014063B410(Visitor_140628350 tVisitor);   // 0x000000014063B410
};

Range_140628350 sub_000000014063B630(void* pSource);   // 0x000000014063B630

class Owner_140628350
{
public:
    void* pSource;                  // 0x00
    void* p08;                      // 0x08
    void* pList;                    // 0x10

    void sub_0000000140628350();
};

// Visits the source's range with a visitor that sees the owner, its list and itself.
// 0x0000000140628350
void Owner_140628350::sub_0000000140628350()
{
    void* pListCopy = pList;
    Owner_140628350* pSelf = this;
    Range_140628350 tRange = sub_000000014063B630(pSource);
    Visitor_140628350 tVisitor;
    tVisitor.pOwner = this;
    tVisitor.ppList = &pListCopy;
    tVisitor.ppSelf = &pSelf;
    tRange.sub_000000014063B410(tVisitor);
}
