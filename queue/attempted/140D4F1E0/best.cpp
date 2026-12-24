struct Message_140D4F1E0
{
    int nSize;              // 0x00
    int nPad04;
    short nType;            // 0x08
    bool bFlag;             // 0x0A
    float fA;               // 0x0C
    float fB;               // 0x10
    float fC;               // 0x14
    float fD;               // 0x18

    Message_140D4F1E0() {}
};

struct Source_140D4F1E0
{
    char aPad0000[0xC64];
    float fA;               // 0x0C64
    char aPad0C68[0x958C - 0xC68];
    float fC;               // 0x958C
    char aPad9590[0x9D5C - 0x9590];
    float fB;               // 0x9D5C
    char aPad9D60[0x9FB4 - 0x9D60];
    float fD;               // 0x9FB4
};

struct Manager_140D4F1E0
{
    char aPad00[0x80];
    void* pSink;            // 0x80
};

extern Manager_140D4F1E0* g_00000001418A95B8;   // 0x00000001418A95B8
void sub_0000000140D25750(void* pSink, Message_140D4F1E0* pMessage);   // 0x0000000140D25750

inline void SendFloats_140D4F1E0(float fA, float fB, float fD, float fC)
{
    Message_140D4F1E0 tMessage;
    tMessage.nSize = sizeof(Message_140D4F1E0);
    tMessage.nType = 3;
    tMessage.bFlag = true;
    tMessage.fA = fA;
    tMessage.fB = fB;
    tMessage.fC = fC;
    tMessage.fD = fD;
    sub_0000000140D25750(g_00000001418A95B8->pSink, &tMessage);
}

// Sends a type-3 message with four of the source's floats to the manager's sink.
// 0x0000000140D4F1E0
void sub_0000000140D4F1E0(void* pThis, const Source_140D4F1E0* pSource)
{
    SendFloats_140D4F1E0(pSource->fA, pSource->fB, pSource->fD, pSource->fC);
}
