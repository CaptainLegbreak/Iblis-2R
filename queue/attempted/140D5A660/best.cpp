// Checks that two different slots are valid and connects them: both indices in range, the first slot occupied, and
// the connect call succeeding (0 is success).
struct Slot_140D5A660
{
    void* pObject;                          // 0x00
    void* pExtra;                           // 0x08
};

int sub_0000000140D95B50(void* pFrom, void* pTo);   // 0x0000000140D95B50

struct Graph_140D5A660
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual bool IsReady();                 // 0x28
    char pad08[0x158 - 0x08];
    Slot_140D5A660* pSlots;                 // 0x158
    unsigned long long nSlots;              // 0x160

    bool Connect(unsigned int nFrom, unsigned int nTo);
};

// 0x0000000140D5A660
bool Graph_140D5A660::Connect(unsigned int nFrom, unsigned int nTo)
{
    if (nFrom == nTo)
        return false;
    if (!IsReady())
        return false;
    if (nFrom >= nSlots || nTo >= nSlots)
        return false;
    void* pObject = pSlots[nFrom].pObject;
    if (!pObject)
        return false;
    if (sub_0000000140D95B50(pObject, pSlots[nTo].pObject) != 0)
        return false;
    return true;
}
