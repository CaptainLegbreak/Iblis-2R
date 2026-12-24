struct Source_1410EB0B0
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
struct Reader_1410EB0B0
{
    char unk0x00[0x08];
    Source_1410EB0B0* pSource;              // 0x08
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
// 0x00000001410EB0B0
int sub_00000001410EB0B0(Reader_1410EB0B0* pReader, int nOffset)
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
