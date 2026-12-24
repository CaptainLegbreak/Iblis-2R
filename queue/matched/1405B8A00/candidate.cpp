class Owner_1405B8A00;

struct Visitor_1405B8A00
{
    Owner_1405B8A00* pOwner;        // 0x00
    void** ppList;                  // 0x08
    Owner_1405B8A00** ppSelf;       // 0x10
};

struct Range_1405B8A00
{
    void* pFirst;                   // 0x00

    void sub_00000001405CBAA0(Visitor_1405B8A00 tVisitor);   // 0x00000001405CBAA0
};

Range_1405B8A00 Assure(void* pSource);   // 0x00000001405CBCC0

class Owner_1405B8A00
{
public:
    void* pSource;                  // 0x00
    void* p08;                      // 0x08
    void* pList;                    // 0x10

    void sub_00000001405B8A00();
};

// Visits the source's range with a visitor that sees the owner, its list and itself.
// 0x00000001405B8A00
void Owner_1405B8A00::sub_00000001405B8A00()
{
    void* pListCopy = pList;
    Owner_1405B8A00* pSelf = this;
    Range_1405B8A00 tRange = Assure(pSource);
    Visitor_1405B8A00 tVisitor;
    tVisitor.pOwner = this;
    tVisitor.ppList = &pListCopy;
    tVisitor.ppSelf = &pSelf;
    tRange.sub_00000001405CBAA0(tVisitor);
}
