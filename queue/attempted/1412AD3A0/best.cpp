struct sub_00000001412ACE10_Interface
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5(unsigned int nHash, int nKind, int nValue, void* pFirst, void* pSecond) = 0;
};

extern sub_00000001412ACE10_Interface* g_0000000141EBC5B8;   // 0x0000000141EBC5B8

// 0x00000001412AD3A0
void sub_00000001412AD3A0(int nValue, void* pFirst, void* pSecond)
{
    g_0000000141EBC5B8->Slot5(0x1E688C05, 1, nValue, pFirst, pSecond);
}
