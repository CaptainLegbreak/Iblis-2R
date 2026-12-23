struct Unk1406D09F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void* Slot2(void* pArg, __int64 nSize, int nAlignment);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// 0x00000001406D09F0
void* sub_00000001406D09F0(void* pArg1, void* pArg2, int nSize, void* pArg4)
{
    // the object is declared opaque so the virtual call is not devirtualized
    return reinterpret_cast<Unk1406D09F0*>((char*)&g_0000000141A87F18)->Slot2(pArg4, nSize, 16);
}
