void sub_0000000140A37810(char* pOuter);   // 0x0000000140A37810

struct Resource_140A2F2A0
{
    void* pVtable;
    void* pData;                            // 0x08
};

void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

struct Device_140A38170
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Copy(void* pSource, unsigned int nY, void* pTarget, unsigned long long nX, unsigned long long nZ);   // slot 15 (+0x78)
};

struct Texture_140A38170
{
    char _unk0x00[8];
    void* pHandle;                          // 0x08
    char _unk0x10[0x50];
    Resource_140A2F2A0* pResource;          // 0x60
};

struct Offset_140A38170
{
    unsigned int nX;                        // 0x00
    unsigned int nY;                        // 0x04
    unsigned int nZ;                        // 0x08
};

struct Owner_140A38170
{
    char _unk0x00[0x30];
    Device_140A38170* pDevice;              // 0x30
    char _unk0x38[8];
    void* pPending;                         // 0x40
    char _unk0x48[0x10];
    void* pSink;                            // 0x58

    void sub_0000000140A38170(Texture_140A38170* pTarget, Texture_140A38170* pSource, Offset_140A38170* pOffset);
};

// Flushes the owner when something is pending, copies the source into the target at the offset, then hands each
// texture's resource to the sink.
// 0x0000000140A38170
void Owner_140A38170::sub_0000000140A38170(Texture_140A38170* pTarget, Texture_140A38170* pSource, Offset_140A38170* pOffset)
{
    if (pPending)
        sub_0000000140A37810((char*)this);
    pDevice->Copy(pSource->pHandle, pOffset->nY, pTarget->pHandle, pOffset->nX, pOffset->nZ);
    Resource_140A2F2A0* pResource = pTarget->pResource;
    if (pResource && pResource->pData)
        sub_0000000140A1EA30(pSink, pResource);
    pResource = pSource->pResource;
    if (pResource && pResource->pData)
        sub_0000000140A1EA30(pSink, pResource);
}
