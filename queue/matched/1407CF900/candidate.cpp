void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct ChunkStore_1407CF900
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16();
    virtual void MarkChunkResident(long long nChunk);   // slot 17 (+0x88)
};

struct TactInstance_1407CF900
{
    unsigned char pad00[0x9F8];
    ChunkStore_1407CF900* pChunkStore;      // 0x9F8
};

struct TactHolder_1407CF900
{
    TactInstance_1407CF900* pInstance;      // 0x00
};

struct Storage_1407CF900
{
    unsigned char pad00[0xD1];
    bool bEnabled;                          // 0xD1
    unsigned char padD2[0x128 - 0xD2];
    TactHolder_1407CF900* pTact;            // 0x128
};

extern Storage_1407CF900* g_0000000141E53618;   // 0x0000000141E53618

// Marks one storage chunk resident through the tact instance, logging when there is none.
// 0x00000001407CF900
void sub_00000001407CF900(int nChunk)
{
    Storage_1407CF900* pStorage = g_0000000141E53618;
    if (pStorage && pStorage->pTact && pStorage->bEnabled)
    {
        TactInstance_1407CF900* pInstance = pStorage->pTact->pInstance;
        if (!pInstance)
        {
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to mark chunk resident. Invalid tact instance.");
            return;
        }
        pInstance->pChunkStore->MarkChunkResident(nChunk);
    }
}
