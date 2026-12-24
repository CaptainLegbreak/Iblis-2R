// Formats the message (when there is one) into a 1 KB buffer and hands it to the log sink, marking it as shown when
// the current display mode lets this level through.
extern void* g_000000014169BD98[];   // 0x000000014169BD98

struct BufferWriter_140B474D0
{
    void** pVtbl;                                   // 0x00
    char* pBegin;                                   // 0x08
    char* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};

void sub_0000000140B47700(const char* szFormat, void* pArgs, void* pLocale, BufferWriter_140B474D0* pBuffer);   // 0x0000000140B47700

struct LogConfig_1409A28E0
{
    char pad00[0xC];
    unsigned char nMode;                            // 0x0C
};

struct LogSink_1409A28E0
{
    virtual void Slot0();
    virtual void Write(unsigned char nLevel, void* pArg3, void* pArg4, int nFlags, const char* szText);
};

struct Logger_1409A28E0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual LogConfig_1409A28E0* GetConfig();       // slot 16
    char pad08[0x10];
    LogSink_1409A28E0* pSink;                       // 0x18
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct Arg4_1409A28E0
{
    void* pArg4;
    Arg4_1409A28E0(void* pArg4In) : pArg4(pArg4In) {}
};

// 0x00000001409A28E0
void sub_00000001409A28E0(Logger_1409A28E0* pThis, unsigned char nLevel, void* pArg3, Arg4_1409A28E0 tArg4, int nFlags,
    const char* szFormat, void* pArgs)
{
    char szText[0x400];
    if (szFormat)
    {
        BufferWriter_140B474D0 tWriter;
        tWriter.pVtbl = g_000000014169BD98;
        tWriter.pBegin = szText;
        tWriter.pCursor = szText;
        tWriter.nCapacity = 0x400;
        sub_0000000140B47700(szFormat, pArgs, 0, &tWriter);
        char* pEnd = tWriter.pCursor;
        if ((unsigned long long)(pEnd - tWriter.pBegin) >= tWriter.nCapacity)
            pEnd = tWriter.pBegin + tWriter.nCapacity - 1;
        *pEnd = 0;
    }
    LogSink_1409A28E0* pSink = pThis->pSink;
    bool bShown;
    switch (pThis->GetConfig()->nMode)
    {
    case 1:
        bShown = nLevel >= 2;
        break;
    case 2:
        bShown = nLevel >= 1;
        break;
    case 3:
        bShown = true;
        break;
    default:
        bShown = false;
        break;
    }
    pSink->Write(nLevel, pArg3, tArg4.pArg4, bShown ? nFlags | 2 : nFlags, szText);
}
