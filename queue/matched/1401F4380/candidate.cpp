struct Unit {
    int type;
    int classId;
    unsigned char reserved[437];
    unsigned char tableIndex;
};
struct D2ItemsTxt {
    unsigned char reserved[286];
    unsigned char width;
    unsigned char height;
};
struct Record_14025BCE0;
Record_14025BCE0* sub_000000014025BCE0(unsigned char, unsigned);   // 0x000000014025BCE0

struct sub_0000000140189160_Node {char unk0x00[0x30];sub_0000000140189160_Node* pParent;char unk0x38[0x48];float fScale;};
static float sub_0000000140189160(sub_0000000140189160_Node* p);
// 0x0000000140189160
static __declspec(noinline) float sub_0000000140189160(sub_0000000140189160_Node* p){return (p->pParent?sub_0000000140189160(p->pParent):1.0f)*p->fScale;}

inline float Scale_1401F4380(sub_0000000140189160_Node* p)
{
    return (p->pParent ? sub_0000000140189160(p->pParent) : 1.0f) * p->fScale;
}

struct Point_1401F4380
{
    int x;
    int y;
};

// How the item is drawn: only the switch at 0x04 is set here.
struct Style_1401F4380
{
    int nColor;                             // 0x00
    bool bShade;                            // 0x04
};
void sub_0000000140167930(Unit* pItem, Point_1401F4380 tPosition, float fScale, const Style_1401F4380* pStyle);   // 0x0000000140167930

// The same, as the grid hands it back.
struct Place_1401F4380
{
    int x;
    int y;
    void* pOwner;                           // the result is wider than the two numbers; the rest is not read here
    Place_1401F4380(int nX, int nY) : x(nX), y(nY), pOwner(nullptr) {}
    Place_1401F4380(const Place_1401F4380& t) : x(t.x), y(t.y), pOwner(t.pOwner) {}
};

inline Point_1401F4380 ToPoint_1401F4380(Place_1401F4380 t) { return { t.x, t.y }; }

struct Grid_1401F4380
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22();
    virtual Point_1401F4380 CellOf(Unit* pItem);                                    // 0xB8
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29();
    virtual Place_1401F4380 CentreOf(Point_1401F4380 tSize, Point_1401F4380 tCell);   // 0xF0

    void DrawItem(Unit* pItem);
};

inline void ItemCells_1401F4380(Unit* pItem, unsigned char* pWidth, unsigned char* pHeight)
{
    if (pItem->type == 4)
    {
        D2ItemsTxt* pRecord = (D2ItemsTxt*)sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
        if (pRecord)
        {
            *pWidth = pRecord->width;
            *pHeight = pRecord->height;
        }
    }
}

inline Point_1401F4380 ItemSize_1401F4380(Unit* pItem)
{
    unsigned char nWidth;
    unsigned char nHeight;
    ItemCells_1401F4380(pItem, &nWidth, &nHeight);
    return { nWidth, nHeight };
}

// Draws an item over the cells it takes up.
// 0x00000001401F4380
void Grid_1401F4380::DrawItem(Unit* pItem)
{
    if (!pItem)
        return;
    Style_1401F4380 tStyle;
    tStyle.bShade = false;
    const float fScale = Scale_1401F4380((sub_0000000140189160_Node*)this);
    const Place_1401F4380 tC = CentreOf(ItemSize_1401F4380(pItem), CellOf(pItem));
    sub_0000000140167930(pItem, ToPoint_1401F4380(tC), fScale, &tStyle);
}
