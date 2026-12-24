// Empties an entity's list of shapes: lets go of each shape's shared body, releases the meshes of the two kinds that own one,
// destroys the shapes and forgets them.

struct Resource_1405D3480
{
    void Release();   // 0x00000001405D3480
};
// Holds a counted resource.
struct ResourceRef_1405B1800
{
    Resource_1405D3480* p;
    void Reset()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
};
struct Value_1405A7020;
void sub_00000001406FFCC0(Value_1405A7020* pValue);   // 0x00000001406FFCC0
struct Element_1405AF7A0;
void sub_00000001405B0880(Element_1405AF7A0* pElement);   // 0x00000001405B0880

struct Shape_1405B1800
{
    char unk0x00[0x50];
    ResourceRef_1405B1800 tRef;             // 0x50
    char unk0x58[0x5A - 0x58];
    short nKind;                            // 0x5A
    char unk0x5C[0x88 - 0x5C];
    char tHull[0x90 - 0x88];                // 0x88
    char tMesh[0xB4 - 0x90];                // 0x90
    int nHullVertices;                      // 0xB4
    int nHullFaces;                         // 0xB8
    int nMeshVertices;                      // 0xBC
    int nMeshFaces;                         // 0xC0
    char unk0xC4[0x100 - 0xC4];

    __forceinline ~Shape_1405B1800() { sub_00000001405B0880(reinterpret_cast<Element_1405AF7A0*>(this)); }
};
struct ShapeArray_1405B1800
{
    Shape_1405B1800* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Shape_1405B1800* begin() { return pData; }
    Shape_1405B1800* end() { return pData + nSize; }
    void Clear()
    {
        for (Shape_1405B1800 *p = begin(), *pEnd = end(); p != pEnd; ++p)
            p->~Shape_1405B1800();
        nSize = 0;
    }
};
struct Shapes_1405B1800
{
    char unk0x00[0x50];
    ShapeArray_1405B1800 tShapes;           // 0x50
    char unk0x68[0x190 - 0x68];
};
struct Pool_1404CE0C0
{
    void* pVtbl;                            // 0x00
    unsigned int** ppPages;                 // 0x08
    char unk0x10[0x38 - 0x10];
    Shapes_1405B1800* pItems;               // 0x38

    unsigned int Index(unsigned int nEntity) const
    {
        return ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
};
struct Registry_1404CE0C0
{
    Pool_1404CE0C0& Assure();   // 0x00000001404CE0C0
};

inline void Release_1405B1800(Shape_1405B1800& tShape)
{
    tShape.tRef.Reset();
    switch (tShape.nKind)
    {
    case 3:
        if (tShape.nMeshVertices >= 4 && tShape.nMeshFaces >= 4)
            sub_00000001406FFCC0(reinterpret_cast<Value_1405A7020*>(tShape.tMesh));
        break;
    case 4:
        if (tShape.nHullVertices >= 4 && tShape.nHullFaces >= 4)
            sub_00000001406FFCC0(reinterpret_cast<Value_1405A7020*>(tShape.tHull));
        break;
    }
}

// 0x00000001405B1800
void sub_00000001405B1800(Registry_1404CE0C0& tRegistry, unsigned int nEntity)
{
    Pool_1404CE0C0& tPool = tRegistry.Assure();
    Shapes_1405B1800* pShapes = &tPool.pItems[tPool.ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    for (Shape_1405B1800& tShape : pShapes->tShapes)
        Release_1405B1800(tShape);
    pShapes->tShapes.Clear();
}
