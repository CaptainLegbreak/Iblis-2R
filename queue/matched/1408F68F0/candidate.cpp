#pragma pack(push, 4)
// One member of a described record; the list ends at a type of 0.
struct Member_1408F68F0
{
    int nType;                              // 0x00
    const char* szName;                     // 0x04
    char aUnk0C[0x20];
};
#pragma pack(pop)

struct Layout_1408F68F0
{
    Member_1408F68F0* pMembers;             // 0x00
};

struct Vertices_1408F68F0
{
    void* pUnk0;                            // 0x00
    Layout_1408F68F0* pLayout;              // 0x08
};

inline bool IsSameName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    unsigned char cRight = (unsigned char)*szRight++;
    int nRight = cRight;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        char cLeft = *szLeft++;
        nLeft = (unsigned char)cLeft;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}

inline bool HasMember(const Member_1408F68F0* pMember, const char* szName)
{
    for (; pMember->nType; ++pMember)
    {
        if (IsSameName(pMember->szName, szName))
            return true;
    }
    return false;
}

// True when the vertices carry both bone weights and bone indices.
// 0x00000001408F68F0
bool sub_00000001408F68F0(const Vertices_1408F68F0* pVertices)
{
    const Member_1408F68F0* pMembers = pVertices->pLayout->pMembers;
    const bool bWeights = HasMember(pMembers, "BoneWeights");
    const bool bIndices = HasMember(pMembers, "BoneIndices");
    return bWeights && bIndices;
}
