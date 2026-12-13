extern const char g_00000001416D2B78[];   // 0x00000001416D2B78

class Target_000000014110DF90
{
public:
    virtual void Slot0();
    virtual void Apply(const void* pValue);   // vtable slot 1
};

struct Tagged_000000014110DF90
{
    unsigned long long nValue;

    Target_000000014110DF90* Get()
    {
        if (*(const unsigned char*)this & 1)
        {
            return (Target_000000014110DF90*)(nValue & ~1ULL);
        }
        return (Target_000000014110DF90*)this;
    }
};

struct Message_000000014110DF90 { char pad0[0x30]; Tagged_000000014110DF90 tTarget; };

// 0x000000014110DF90
void sub_000000014110DF90(Message_000000014110DF90* pMessage, const int* pValue)
{
    if (*pValue != 0)
    {
        pMessage->tTarget.Get()->Apply(pValue);
        return;
    }
    pMessage->tTarget.Get()->Apply(g_00000001416D2B78);
}
