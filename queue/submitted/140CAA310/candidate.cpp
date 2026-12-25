struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AFEE8[];   // 0x00000001416AFEE8
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the caller passes the constructor its two arguments, which its body may never read
struct InlineString16
{
    char aData[0x28];
    InlineString16();   // 0x000000014005EDF0
};
struct Base_140CAA310
{
    const void* pVtbl;
    char base[0x168 - 0x08];
};
struct Object_140CAA310 : Base_140CAA310
{
    void* p168;                   // 0x168
    InlineString16 aStrings[3];             // 0x170
};
struct Factory_140CAA310
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

// 0x0000000140CAA310
Object_140CAA310* sub_0000000140CAA310(void*, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Factory_140CAA310*>((char*)&g_0000000141998D18)->Allocate(0x1E8, 4);
    if (pMemory)
    {
        Object_140CAA310* pThis = (Object_140CAA310*)pMemory;
        Object_1405FEA10(pThis, pFirst, pSecond);
        pThis->pVtbl = g_00000001416AFEE8;
        pThis->p168 = nullptr;
        InlineString16* p = pThis->aStrings;
        for (unsigned long long i = 3; i != 0; --i, ++p)
            p->InlineString16::InlineString16();
        return pThis;
    }
    return nullptr;
}
