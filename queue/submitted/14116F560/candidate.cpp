struct Source_14116F560
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int GetPosition(void* hHandle);              // 0x28
    virtual void Slot6();
    virtual void Seek(void* hHandle, int nOffset);       // 0x38
    virtual void Slot8();
    virtual void Reset(void* hHandle);                   // 0x48
};
struct Reader_14116F560
{
    char unk0x00[0x08];
    Source_14116F560* pSource;              // 0x08
    char unk0x10[0x18 - 0x10];
    void* hHandle;                          // 0x18
    int nPosition;                          // 0x20
    char unk0x24[0x40 - 0x24];
    long long nPending;                     // 0x40
    char unk0x48[0x80 - 0x48];
    char* pText;                            // 0x80
    long long nTextLength;                  // 0x88
    char unk0x90[0xA8 - 0x90];
    short nFlags;                           // 0xA8
};
// Rewinds the reader's source, seeks to the given offset, clears the text and pending state, and reads back the
// position. Returns the offset.
// 0x000000014116F560
int sub_000000014116F560(Reader_14116F560* pReader, int nOffset)
{
    pReader->pSource->Reset(pReader->hHandle);
    pReader->pSource->Seek(pReader->hHandle, nOffset);
    *pReader->pText = 0;
    pReader->nTextLength = 0;
    pReader->nFlags = 0;
    pReader->nPending = 0;
    pReader->nPosition = pReader->pSource->GetPosition(pReader->hHandle);
    return nOffset;
}
