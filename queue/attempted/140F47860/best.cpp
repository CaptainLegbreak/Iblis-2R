struct Unk1408DF570Quat
{
    float x, y, z, w;
};

struct Matrix_140FCA380
{
    Unk1408DF570Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_140FCA380 AlignedMatrix_140FCA380;
extern AlignedMatrix_140FCA380 g_0000000141FA2680;   // 0x0000000141FA2680
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

struct Key_140F47860
{
    void* pFirst;
    int nId;
    int nExtra;
};

struct Event_140F47860
{
    int nType = 0;                      // 0x00
    int nId;                            // 0x04
    void* p08 = nullptr;
    void* p10 = nullptr;
    void* p18 = nullptr;
    void* p20 = nullptr;
    void* p28 = nullptr;
    void* p30 = nullptr;
    void* p38 = nullptr;
    void* p40 = nullptr;
    void* p48 = nullptr;
    void* p50 = nullptr;
    void* p58 = nullptr;
    void* p60 = nullptr;
    void* p68 = nullptr;
    void* p70 = nullptr;
    Key_140F47860 tKey;                 // 0x78
    void* pExtra;                       // 0x88
    int n90 = 0;                        // 0x90
    int n94 = -1;                       // 0x94
    int n98 = -1;                       // 0x98

    Event_140F47860(const Key_140F47860& tKeyIn, void* pExtraIn)
        : nId(tKeyIn.nId), tKey(tKeyIn), pExtra(pExtraIn)
    {
    }
};

struct Handler_140F47860
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual bool OnMode3(const Matrix_140FCA380& tMatrix, const Event_140F47860& tEvent);
    virtual bool OnMode2(const Matrix_140FCA380& tMatrix, const Event_140F47860& tEvent);
    virtual bool OnMode1(const Matrix_140FCA380& tMatrix, const Event_140F47860& tEvent);
};

struct Owner_140F47860
{
    char aPad[0x18];
    Handler_140F47860* pHandler;        // 0x18
};

// Builds an event from the key and passes it to the handler slot for mode 1, 2 or 3 with the identity matrix.
// 0x0000000140F47860
bool sub_0000000140F47860(Owner_140F47860* pThis, const Key_140F47860& tKey, int nMode, void* pExtra)
{
    Handler_140F47860* pHandler = pThis->pHandler;
    if (!pHandler)
        return false;
    Event_140F47860 tEvent(tKey, pExtra);
    switch (nMode)
    {
    case 1:
        return pHandler->OnMode1(g_0000000141FA2680, tEvent);
    case 2:
        return pHandler->OnMode2(g_0000000141FA2680, tEvent);
    case 3:
        return pHandler->OnMode3(g_0000000141FA2680, tEvent);
    }
    return false;
}
