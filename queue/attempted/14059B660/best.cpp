struct Value_14059B660
{
    float aValues[6];                       // 0x00
};

struct Handle_14059B660
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08

    Handle_14059B660(Handle_14059B660&& other) : pObject(other.pObject), pControl(other.pControl)
    {
        other.pObject = nullptr;
        other.pControl = nullptr;
    }
    ~Handle_14059B660();
};

void sub_0000000140557450(Value_14059B660 value, Handle_14059B660 handle);   // 0x0000000140557450

struct Owner_14059B660
{
    void* pVtbl;                            // 0x00
    Value_14059B660 value;                  // 0x08
};

// 0x000000014059B660
void sub_000000014059B660(const Owner_14059B660* pOwner, Handle_14059B660&& handle)
{
    sub_0000000140557450(pOwner->value, static_cast<Handle_14059B660&&>(handle));
}
