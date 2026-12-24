struct Unk140660E50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void* Slot2(void* pArg, __int64 nSize, int nAlignment);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// 0x0000000140660E50
void* sub_0000000140660E50(void* pArg1, void* pArg2, int nSize, void* pArg4)
{
    // the object is declared opaque so the virtual call is not devirtualized
    return reinterpret_cast<Unk140660E50*>((char*)&g_0000000141998D18)->Slot2(pArg4, nSize, 16);
}
