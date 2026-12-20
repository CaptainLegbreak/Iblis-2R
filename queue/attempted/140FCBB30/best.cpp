struct Unk140950E60Quat
{
    float x, y, z, w;
};

struct Matrix_14104E650
{
    Unk140950E60Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_14104E650 AlignedMatrix_14104E650;
extern AlignedMatrix_14104E650 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

struct Key_140FCBB30
{
    void* pFirst;
    int nId;
    int nExtra;
};

struct Event_140FCBB30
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
    Key_140FCBB30 tKey;                 // 0x78
    void* pExtra;                       // 0x88
    int n90 = 0;                        // 0x90
    int n94 = -1;                       // 0x94
    int n98 = -1;                       // 0x98

    Event_140FCBB30(const Key_140FCBB30& tKeyIn, void* pExtraIn)
        : nId(tKeyIn.nId), tKey(tKeyIn), pExtra(pExtraIn)
    {
    }
};

struct Handler_140FCBB30
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual bool OnMode3(const Matrix_14104E650& tMatrix, const Event_140FCBB30& tEvent);
    virtual bool OnMode2(const Matrix_14104E650& tMatrix, const Event_140FCBB30& tEvent);
    virtual bool OnMode1(const Matrix_14104E650& tMatrix, const Event_140FCBB30& tEvent);
};

struct Owner_140FCBB30
{
    char aPad[0x18];
    Handler_140FCBB30* pHandler;        // 0x18
};

// Builds an event from the key and passes it to the handler slot for mode 1, 2 or 3 with the identity matrix.
// 0x0000000140FCBB30
bool sub_0000000140FCBB30(Owner_140FCBB30* pThis, const Key_140FCBB30& tKey, int nMode, void* pExtra)
{
    Handler_140FCBB30* pHandler = pThis->pHandler;
    if (!pHandler)
        return false;
    Event_140FCBB30 tEvent(tKey, pExtra);
    switch (nMode)
    {
    case 1:
        return pHandler->OnMode1(g_0000000142091C90, tEvent);
    case 2:
        return pHandler->OnMode2(g_0000000142091C90, tEvent);
    case 3:
        return pHandler->OnMode3(g_0000000142091C90, tEvent);
    }
    return false;
}
