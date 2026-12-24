void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct ChunkStore_14075E9C0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16();
    virtual void MarkChunkResident(long long nChunk);   // slot 17 (+0x88)
};

struct TactInstance_14075E9C0
{
    unsigned char pad00[0x9F8];
    ChunkStore_14075E9C0* pChunkStore;      // 0x9F8
};

struct TactHolder_14075E9C0
{
    TactInstance_14075E9C0* pInstance;      // 0x00
};

struct Storage_14075E9C0
{
    unsigned char pad00[0xD1];
    bool bEnabled;                          // 0xD1
    unsigned char padD2[0x128 - 0xD2];
    TactHolder_14075E9C0* pTact;            // 0x128
};

extern Storage_14075E9C0* g_0000000141D64398;   // 0x0000000141D64398

// Marks one storage chunk resident through the tact instance, logging when there is none.
// 0x000000014075E9C0
void sub_000000014075E9C0(int nChunk)
{
    Storage_14075E9C0* pStorage = g_0000000141D64398;
    if (pStorage && pStorage->pTact && pStorage->bEnabled)
    {
        TactInstance_14075E9C0* pInstance = pStorage->pTact->pInstance;
        if (!pInstance)
        {
            sub_0000000140B57020("tact", 4, "<>", 0, "Unable to mark chunk resident. Invalid tact instance.");
            return;
        }
        pInstance->pChunkStore->MarkChunkResident(nChunk);
    }
}
