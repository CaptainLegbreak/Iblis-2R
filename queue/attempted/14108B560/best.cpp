struct Component_14108B560
{
    unsigned int nKind;                     // 0x00
    int nFormat;                            // 0x04
    int aUnk08[3];                          // 0x08
};

struct Layout_14108B560
{
    void* p00;                              // 0x00
    Component_14108B560* pComponents;       // 0x08
    unsigned int nComponents;               // 0x10
};

struct Buffer_14108B560
{
    unsigned char* pData;                   // 0x00
    int n08;                                // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Streams_14108B560
{
    char aUnk00[0x38];
    Layout_14108B560* pLayout;              // 0x38
    Buffer_14108B560* pBuffers;             // 0x40
    int n48;                                // 0x48
    unsigned int nBuffersPerPart;           // 0x4C
    unsigned int nFirst;                    // 0x50
    unsigned int nCount;                    // 0x54
};

struct Channel_14108B560
{
    unsigned int nKind;                     // 0x00
    int aUnk04[4];                          // 0x04
};

struct Declaration_14108B560
{
    char aUnk00[0x78];
    Channel_14108B560* pChannels;           // 0x78
    unsigned int nChannels;                 // 0x80
};

struct Mesh_14108B560
{
    char aUnk00[0x10];
    void* p10;                              // 0x10
    char aUnk18[0x20];
    Declaration_14108B560* pDeclaration;    // 0x38
};

struct Object_14108B560
{
    char aUnk00[0x98];
    Mesh_14108B560* pMesh;                  // 0x98
    char aUnkA0[0x10];
    Streams_14108B560* pStreams;            // 0xB0
};

struct Target_14108B560
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

extern unsigned int g_0000000141D38140;   // 0x0000000141D38140



// The place of the component of a kind in the layout, or the "none" index.
inline unsigned int FindComponent(const Layout_14108B560* pLayout, unsigned int nKind)
{
    for (unsigned int i = 0; i < pLayout->nComponents; ++i)
    {
        if (nKind == pLayout->pComponents[i].nKind)
            return i;
    }
    return g_0000000141D38140;
}

// Copies one channel's 8 byte elements out of the object's streams. False when the object has no such channel in that
// format.
// 0x000000014108B560
bool sub_000000014108B560(Target_14108B560* pTarget, unsigned int nChannel, Object_14108B560* pObject, int nFormat)
{
    Mesh_14108B560* pMesh = pObject->pMesh;
    if (!pMesh || !pMesh->p10)
        return false;
    
    Streams_14108B560* pStreams = pObject->pStreams;
    bool bResult = false;
    if (pStreams)
    {
        
        if (nChannel >= pMesh->pDeclaration->nChannels)
            return false;
        Layout_14108B560* pLayout = pStreams->pLayout;
        unsigned int nComponent = FindComponent(pLayout, pMesh->pDeclaration->pChannels[nChannel].nKind);
        if (nComponent != g_0000000141D38140 && pLayout->pComponents[nComponent].nFormat == nFormat)
        {
            Buffer_14108B560* pBuffer = (Buffer_14108B560*)((char*)pStreams->pBuffers + nComponent * pStreams->nBuffersPerPart);
            struct W_nStride_6 { unsigned int v; }; W_nStride_6 w_nStride; w_nStride.v = pBuffer->nStride; unsigned int& nStride = w_nStride.v;
            if (nStride - 1 > 6)
            {
                unsigned char* pSource = pBuffer->pData + nStride * pStreams->nFirst;
                if (pSource && pStreams->nCount)
                {
                    for (unsigned int i = 0; i < pTarget->nCount; ++i)
                    { unsigned long long* pTo = (unsigned long long*)(pTarget->pData + i * pTarget->nStride); const unsigned long long* pFrom = (unsigned long long*)(pSource + nStride * i); *pTo = *pFrom; }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
