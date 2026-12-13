// 0x00000001413A6EA0  clears the owner's name string with an empty temporary
struct String_1413A6EA0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};
struct Allocator_1413A6EA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Owner_1413A6EA0
{
    char pad00[0x78];
    String_1413A6EA0 tName;                 // 0x78
};
struct Holder_1413A6EA0
{
    char pad00[0x18];
    Owner_1413A6EA0* pOwner;                // 0x18
};
void sub_000000014005CDA0(void* pString, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
void sub_0000000140088E90(String_1413A6EA0* pDst, String_1413A6EA0* pSrc);   // 0x0000000140088E90
Allocator_1413A6EA0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// 0x00000001413A6EA0
int sub_00000001413A6EA0(Holder_1413A6EA0* pHolder)
{
    Owner_1413A6EA0* pOwner = pHolder->pOwner;
    String_1413A6EA0 tEmpty;
    sub_000000014005CDA0(&tEmpty, 0, 0);
    sub_0000000140088E90(&pOwner->tName, &tEmpty);
    if (!(tEmpty.nCapacity & 0x8000000000000000ULL))
    {
        char* pData = tEmpty.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    return 0;
}
