struct Unk1408DF570Quat
{
    float x, y, z, w;
};

struct Matrix_140FCA380
{
    Unk1408DF570Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_140FCA380 Store_140F46D30;
extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

struct Value_140F471E0
{
    float fX, fY, fZ, fW;

    Value_140F471E0(const Value_140F471E0& tOther)
        : fX(tOther.fX), fY(tOther.fY), fZ(tOther.fZ), fW(tOther.fW)
    {
    }
};

struct Event_140F471E0
{
    Value_140F471E0 tValue;             // 0x00
    int nType;                          // 0x10
};

struct Handler_140F471E0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual bool OnType1B(const Matrix_140FCA380& tMatrix, void* pContext, Value_140F471E0 tValue);
    virtual bool OnType22(const Matrix_140FCA380& tMatrix, void* pContext, Value_140F471E0 tValue);
};

struct Owner_140F471E0
{
    char aPad[0x18];
    Handler_140F471E0* pHandler;        // 0x18
    Matrix_140FCA380* pMatrix;          // 0x20
};

// Passes events of type 0x1B and 0x22 to the handler with the owner's matrix (identity if none).
// 0x0000000140F471E0
bool sub_0000000140F471E0(Owner_140F471E0* pThis, Event_140F471E0* pEvent, void* pContext)
{
    Handler_140F471E0* pHandler = pThis->pHandler;
    if (!pHandler)
        return false;
    Matrix_140FCA380 tMatrix = pThis->pMatrix ? *pThis->pMatrix : g_0000000141FA2680;
    switch (pEvent->nType)
    {
    case 0x1B:
        return pHandler->OnType1B(tMatrix, pContext, pEvent->tValue);
    case 0x22:
        return pHandler->OnType22(tMatrix, pContext, pEvent->tValue);
    }
    return false;
}
