struct IAllocator_0000000140495B20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes the block and its size
struct Object_140495E00;
void sub_0000000140495E00(Object_140495E00* pThis);   // 0x0000000140495E00
struct Object_140495D10;
void sub_0000000140495D10(Object_140495D10* pThis);   // 0x0000000140495D10
struct Widget_1405FEA90
{
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};

// 0x0000000140495B20
char* sub_0000000140495B20(char* pThis, unsigned int nFlags)
{
    sub_0000000140495E00((Object_140495E00*)(pThis + 0x1A40));
    sub_0000000140495D10((Object_140495D10*)(pThis + 0x180));
    ((Widget_1405FEA90*)pThis)->~Widget_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_0000000140495B20*)((char*)&g_0000000141998D18))->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x1B90);
    }
    return pThis;
}
