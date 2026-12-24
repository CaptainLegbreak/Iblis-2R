// 0x00000001408F68F0  true when the vertex declaration has both a "BoneWeights" and a "BoneIndices" element.

static inline bool StringEquals_1408F68F0(const unsigned char* pLeft, const unsigned char* pRight)
{
    int nRight = (bool)*pRight++;
    int nLeft = (unsigned char)*pLeft++;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        auto t1_14 = *pLeft++;
nLeft = (unsigned char)t1_14;
        nRight = (unsigned char)*pRight++;
    }
    return nLeft == nRight;
}

#pragma pack(push, 4)
struct VertexElement_1408F68F0
{
    int nType;                  // 0x00  0 ends the list
    const char* pName;          // 0x04
    char aUnknown0C[0x20];      // 0x0C
};
#pragma pack(pop)

struct VertexLayout_1408F68F0
{
    VertexElement_1408F68F0* pElements;     // 0x00
};

struct Mesh_1408F68F0
{
    void* pUnknown00;                       // 0x00
    VertexLayout_1408F68F0* pLayout;        // 0x08

    bool HasSkinning();
};

static inline bool HasElement_1408F68F0(VertexElement_1408F68F0* pElements, const char* szName)
{
    for (VertexElement_1408F68F0* pElement = pElements; pElement->nType; ++pElement)
    {
        if (StringEquals_1408F68F0((const unsigned char*)pElement->pName, (const unsigned char*)szName))
            return true;
    }
    return false;
}

// 0x00000001408F68F0
bool Mesh_1408F68F0::HasSkinning()
{
    VertexElement_1408F68F0* pElements = pLayout->pElements;
    bool bWeights = HasElement_1408F68F0(pElements, "BoneWeights");
    bool bIndices = HasElement_1408F68F0(pElements, "BoneIndices");
    return bWeights && bIndices;
}
