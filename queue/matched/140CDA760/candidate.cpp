struct Settings_0000000140CDA760 { char pad0[0x1C]; int nValue; };
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };
extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

class Object_0000000140CDA760
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsReady();   // vtable slot 5
};

// 0x0000000140CDA760
bool sub_0000000140CDA760(Object_0000000140CDA760* pObject, int* pValue)
{
    if (!pObject->IsReady())
    {
        return false;
    }
    if (pValue)
    {
        *pValue = g_00000001418A95B8->pSettings->nValue;
    }
    return true;
}
