// Empties an entity's list of shapes: lets go of each shape's shared body, releases the meshes of the two kinds that own one,
// destroys the shapes and forgets them.

struct Resource_140642DF0
{
    void Release();   // 0x0000000140642DF0
};
// Holds a counted resource.
struct ResourceRef_140621150
{
    Resource_140642DF0* p;
    void Reset()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
};
struct Value_140616010;
void sub_000000014076F9C0(Value_140616010* pValue);   // 0x000000014076F9C0
struct Element_14061F0F0;
void sub_00000001406201D0(Element_14061F0F0* pElement);   // 0x00000001406201D0

struct Shape_140621150
{
    char unk0x00[0x50];
    ResourceRef_140621150 tRef;             // 0x50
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

    __forceinline ~Shape_140621150() { sub_00000001406201D0(reinterpret_cast<Element_14061F0F0*>(this)); }
};
struct ShapeArray_140621150
{
    Shape_140621150* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Shape_140621150* begin() { return pData; }
    Shape_140621150* end() { return pData + nSize; }
    void Clear()
    {
        for (Shape_140621150 *p = begin(), *pEnd = end(); p != pEnd; ++p)
            p->~Shape_140621150();
        nSize = 0;
    }
};
struct Shapes_140621150
{
    char unk0x00[0x50];
    ShapeArray_140621150 tShapes;           // 0x50
    char unk0x68[0x190 - 0x68];
};
struct Pool_14053C960
{
    void* pVtbl;                            // 0x00
    unsigned int** ppPages;                 // 0x08
    char unk0x10[0x38 - 0x10];
    Shapes_140621150* pItems;               // 0x38

    unsigned int Index(unsigned int nEntity) const
    {
        return ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
};
struct Registry_14053C960
{
    Pool_14053C960& Assure();   // 0x000000014053C960
};

inline void Release_140621150(Shape_140621150& tShape)
{
    tShape.tRef.Reset();
    switch (tShape.nKind)
    {
    case 3:
        if (tShape.nMeshVertices >= 4 && tShape.nMeshFaces >= 4)
            sub_000000014076F9C0(reinterpret_cast<Value_140616010*>(tShape.tMesh));
        break;
    case 4:
        if (tShape.nHullVertices >= 4 && tShape.nHullFaces >= 4)
            sub_000000014076F9C0(reinterpret_cast<Value_140616010*>(tShape.tHull));
        break;
    }
}

// 0x0000000140621150
void sub_0000000140621150(Registry_14053C960& tRegistry, unsigned int nEntity)
{
    Pool_14053C960& tPool = tRegistry.Assure();
    Shapes_140621150* pShapes = &tPool.pItems[tPool.ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    for (Shape_140621150& tShape : pShapes->tShapes)
        Release_140621150(tShape);
    pShapes->tShapes.Clear();
}
