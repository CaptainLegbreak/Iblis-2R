struct Pair_14059B580
{
    unsigned long long a, b;
};

struct Data_14059B580
{
    Pair_14059B580 tFirst;      // 0x00
    Pair_14059B580 tSecond;     // 0x10
};

struct Handle_14059B580
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08

    Handle_14059B580(Handle_14059B580&& other) : pObject(other.pObject), pControl(other.pControl)
    {
        other.pObject = nullptr;
        other.pControl = nullptr;
    }
};

struct Owner_14059B580
{
    char pad0[0x8];         // 0x00
    Data_14059B580 tData;   // 0x08
};

void sub_0000000140557E40(Data_14059B580 tData, Handle_14059B580 tHandle);   // 0x0000000140557E40

// 0x000000014059B580
void sub_000000014059B580(Owner_14059B580* pOwner, Handle_14059B580* pHandle)
{
    sub_0000000140557E40(pOwner->tData, static_cast<Handle_14059B580&&>(*pHandle));
}
