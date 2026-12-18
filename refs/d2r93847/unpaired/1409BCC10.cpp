// Constructor: clears the pointers at +0x00 and +0xC78, then 0x1409BF920 initialises the rest.

struct sub_00000001409BCC10_Object
{
    void* pValue0x000;                               // +0x000
    char _unk0x008[0xC70];
    void* pValue0xC78;                               // +0xC78

    sub_00000001409BCC10_Object();
    void Init();   // 0x00000001409BF920
};

// 0x00000001409BCC10
sub_00000001409BCC10_Object::sub_00000001409BCC10_Object()
    : pValue0x000(nullptr), pValue0xC78(nullptr)
{
    Init();
}
