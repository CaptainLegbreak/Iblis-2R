// iblis: std:c++17
// Whether a mesh counts as rigid: it does when the type of its "BoneWeights" vertex member says so, or when it has no such
// member, has a single joint, and its parameters ask for single joint skinning.
struct ParameterValue_140938B20
{
    unsigned long long n00;                 // 0x00
    const void* pData;                      // 0x08
};

#pragma pack(push, 4)
struct VertexMember_1408F6810
{
    int nType;                              // 0x00
    const char* szName;                     // 0x04
    char _unk0x0C[0x8];
    bool bFlag;                             // 0x14
    char _unk0x15[0x17];
};

struct VertexData_1408F6810
{
    const VertexMember_1408F6810* pType;    // 0x00
};

struct MeshParameters_1408F6810
{
    const void* pBegin;                     // 0x00
    const void* pEnd;                       // 0x08
};

struct Mesh_1408F6810
{
    char _unk0x00[0x8];
    const VertexData_1408F6810* pVertexData;    // 0x08
    char _unk0x10[0x20];
    int nJoints;                            // 0x30
    char _unk0x34[0x8];
    MeshParameters_1408F6810 tParameters;   // 0x3C
};
#pragma pack(pop)

bool sub_0000000140D8B840(const void* pBegin, const void* pEnd, const char* szName, ParameterValue_140938B20* pValue);   // 0x0000000140D8B840

// non-original: strcmp's comparison loop
inline int StrCmp_14047ED70(const char* szLeft, const char* szRight)
{
    for (;;)
    {
        const int nLeft = (unsigned char)*szLeft++;
        const int nRight = (unsigned char)*szRight++;
        if (!nLeft || nLeft != nRight)
            return nLeft - nRight;
    }
}

inline const VertexMember_1408F6810* GetVertexType(const Mesh_1408F6810* pMesh)
{
    const VertexMember_1408F6810* pType = nullptr;
    if (pMesh->pVertexData)
        pType = pMesh->pVertexData->pType;
    return pType;
}

static inline bool GetBool(const MeshParameters_1408F6810* pParameters, const char* szName, bool bDefault)
{
    ParameterValue_140938B20 tValue;
    if (sub_0000000140D8B840(pParameters->pBegin, pParameters->pEnd, szName, &tValue))
        return *(const bool*)tValue.pData;
    return bDefault;
}

// 0x00000001408F6810
bool sub_00000001408F6810(const Mesh_1408F6810* pMesh)
{
    bool bRigid = false;
    bool bFound = false;
    for (const VertexMember_1408F6810* pMember = GetVertexType(pMesh); pMember && pMember->nType; ++pMember)
    {
        if (!StrCmp_14047ED70(pMember->szName, "BoneWeights"))
        {
            bFound = true;
            bRigid = pMember->bFlag;
            break;
        }
    }
    const bool bSingleJoint = GetBool(&pMesh->tParameters, "needsSingleJointSkinning", false);
    if (!bFound && pMesh->nJoints == 1 && bSingleJoint)
        bRigid = true;
    return bRigid;
}
