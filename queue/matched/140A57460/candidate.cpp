#include <cstring>

struct D3D11_BUFFER_DESC_140A57460
{
    unsigned int ByteWidth;             // 0x00
    int Usage;                          // 0x04
    unsigned int BindFlags;             // 0x08
    unsigned int CPUAccessFlags;        // 0x0C
    unsigned int MiscFlags;             // 0x10
    unsigned int StructureByteStride;   // 0x14
};

struct D3D11_MAPPED_SUBRESOURCE_140A57460
{
    void* pData;                        // 0x00
    unsigned int RowPitch;              // 0x08
    unsigned int DepthPitch;            // 0x0C
};

struct ID3D11Buffer_140A57460;

struct ID3D11Device_140A57460
{
    virtual long QueryInterface(void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long CreateBuffer(const D3D11_BUFFER_DESC_140A57460* pDesc, const void* pInitialData, ID3D11Buffer_140A57460** ppBuffer);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual long GetDeviceRemovedReason();
};

struct ID3D11DeviceContext_140A57460
{
    virtual long QueryInterface(void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual long Map(ID3D11Buffer_140A57460* pResource, unsigned int nSubresource, int nMapType, unsigned int nMapFlags, D3D11_MAPPED_SUBRESOURCE_140A57460* pMapped);
    virtual void Unmap(ID3D11Buffer_140A57460* pResource, unsigned int nSubresource);
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct BufferNode_140A5BBC0
{
    BufferNode_140A5BBC0* pNext;                // 0x00
    unsigned int nKey;                          // 0x08
    ID3D11Buffer_140A57460* pBuffer;            // 0x10
};

// The device's constant buffers, one per key.
struct UIntHashTable_140A5BD30
{
    unsigned long long nBucketCount;            // 0x00
    BufferNode_140A5BBC0** ppBuckets;           // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
void sub_0000000140A5BD30(UIntHashTable_140A5BD30* pMap, unsigned long long nRequested);   // 0x0000000140A5BD30

static __forceinline unsigned long long HashKey(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

inline BufferNode_140A5BBC0** FindLink_140A5BBC0(BufferNode_140A5BBC0** ppLink, unsigned int nKey)
{
    BufferNode_140A5BBC0* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

static __forceinline BufferNode_140A5BBC0* FindOrInsert(UIntHashTable_140A5BD30* pMap, const unsigned int& nKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140A5BD30(pMap, pMap->nBucketCount);

    BufferNode_140A5BBC0** ppBucket = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBucketCount - 1)];
    BufferNode_140A5BBC0** ppNode = FindLink_140A5BBC0(ppBucket, nKey);
    if (!*ppNode)
    {
        BufferNode_140A5BBC0* pNode = (BufferNode_140A5BBC0*)sub_0000000140BB4BD0()->Allocate(sizeof(BufferNode_140A5BBC0), 16);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        pNode->pBuffer = nullptr;
        *ppBucket = pNode;
        ++pMap->nSize;
        if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
            sub_0000000140A5BD30(pMap, pMap->nBucketCount * 2);
        return pNode;
    }
    return *ppNode;
}

// The map's operator[]. Defined here, static, so that what it does with its registers is known, as LTCG knew it.
// 0x0000000140A5BBC0
static __declspec(noinline) ID3D11Buffer_140A57460** sub_0000000140A5BBC0(UIntHashTable_140A5BD30* pMap, const unsigned int& nKey)
{
    return &FindOrInsert(pMap, nKey)->pBuffer;
}

struct Device_140A57460
{
    char unk0x00[0x58];
    ID3D11Device_140A57460* pDevice;            // 0x58
    char unk0x60[0x80 - 0x60];
    ID3D11DeviceContext_140A57460* pContext;    // 0x80
    char unk0x88[0x4B8 - 0x88];
    UIntHashTable_140A5BD30 tConstants;             // 0x4B8
};

struct UploadBuffer_140A57460
{
    char unk0x00[0x08];
    ID3D11Buffer_140A57460* pStatic;            // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned int nSize;                         // 0x14
    char* pData;                                // 0x18
    ID3D11Buffer_140A57460* aBuffers[5];        // 0x20
};

struct Error_140A57460
{
    char nCode;                                 // 0x00
    char nCategory;                             // 0x01
    long hResult;                               // 0x04
};

inline void SetError_140A57460(Error_140A57460* pError, long hResult)
{
    switch (hResult)
    {
    case 0:
        pError->nCode = 0;
        pError->nCategory = 4;
        pError->hResult = 0;
        break;
    case (long)0x8007000E:
        pError->nCode = 2;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    case (long)0x887A0001:
    case (long)0x887A0005:
    case (long)0x887A0006:
    case (long)0x887A0007:
    case (long)0x887A0020:
        pError->nCode = 3;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    default:
        pError->nCode = 1;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    }
}

struct CmdQueue_140A57460
{
    char unk0x00[0x40];
    Device_140A57460* pDevice;                  // 0x40

    ID3D11Buffer_140A57460* UploadConstants(UploadBuffer_140A57460* pBuffer, unsigned int nKey, unsigned int nOffset, unsigned int nSize);
    Error_140A57460 sub_0000000140A15620(int nSeverity, const char* szFunction, Error_140A57460 tError, const char* szFormat, ...);   // 0x0000000140A15620
    // iblis: differs this queue logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// Finds the constant buffer for a key, makes it on first use, then copies the requested byte range into it through a
// discarding map.
// 0x0000000140A57460
ID3D11Buffer_140A57460* CmdQueue_140A57460::UploadConstants(UploadBuffer_140A57460* pBuffer, unsigned int nKey, unsigned int nOffset, unsigned int nSize)
{
    ID3D11Buffer_140A57460** ppBuffer = sub_0000000140A5BBC0(&pDevice->tConstants, nKey);
    if (!*ppBuffer)
    {
        D3D11_BUFFER_DESC_140A57460 tDesc;
        tDesc.MiscFlags = 0;
        tDesc.StructureByteStride = 0;
        tDesc.Usage = 2;
        tDesc.ByteWidth = nSize;
        tDesc.BindFlags = 4;
        tDesc.CPUAccessFlags = 0x10000;

        long hResult = pDevice->pDevice->CreateBuffer(&tDesc, nullptr, ppBuffer);
        if (hResult < 0)
        {
            long hReason = hResult;
            if (hReason == (long)0x887A0005)
            {
                hReason = pDevice->pDevice->GetDeviceRemovedReason();
            }

            Error_140A57460 tError;
            SetError_140A57460(&tError, hReason);
            sub_0000000140A15620(2, "pm_dx11::CmdQueueImpl<struct pm_dx11::ComputeCmdQueueTraits>::UploadConstants", tError, "CreateBuffer Failed");
        }
    }

    if (*ppBuffer)
    {
        ID3D11DeviceContext_140A57460* pContext = pDevice->pContext;
        D3D11_MAPPED_SUBRESOURCE_140A57460 tMapped;
        if (pContext->Map(*ppBuffer, 0, 4, 0, &tMapped) >= 0)
        {
            memcpy(tMapped.pData, pBuffer->pData + nOffset, nSize);
            pContext->Unmap(*ppBuffer, 0);
        }
    }

    return *ppBuffer;
}
