struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& operator=(const String_140035890& t) { return assign(t.pData, t.nSize); }
};
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Target_141356CD0
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141356CD0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_141356CD0* Get() const
    {
        return bHeap ? reinterpret_cast<Target_141356CD0*>(aWords[0] & ~1ull) : reinterpret_cast<Target_141356CD0*>(const_cast<Callback_141356CD0*>(this));
    }
    void Reset()
    {
        if (Target_141356CD0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    bool IsEmpty() const { return (*reinterpret_cast<const unsigned char*>(aWords) & 1) && !(aWords[0] & ~1ull); }
    Callback_141356CD0() {}
    Callback_141356CD0(const Callback_141356CD0& t)
    {
        aWords[0] = 1;
        sub_00000001400781C0(reinterpret_cast<Storage_1400781C0*>(this), reinterpret_cast<Storage_1400781C0*>(const_cast<Callback_141356CD0*>(&t)));
    }
    Callback_141356CD0(Callback_141356CD0&& t)
    {
        sub_000000014008F8C0(aWords, t.aWords);
    }
    Callback_141356CD0& operator=(const Callback_141356CD0& t)
    {
        if (&t != this)
        {
            Reset();
            sub_00000001400781C0(reinterpret_cast<Storage_1400781C0*>(this), reinterpret_cast<Storage_1400781C0*>(const_cast<Callback_141356CD0*>(&t)));
        }
        return *this;
    }
};
struct Settings_141356CD0
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    String_140035890 tName;                 // 0x008
    Callback_141356CD0 t30;                // 0x030
    Callback_141356CD0 t58;                // 0x058
    Callback_141356CD0 t80;                // 0x080
    Callback_141356CD0 tA8;                // 0x0A8
    Callback_141356CD0 tD0;                // 0x0D0
    Callback_141356CD0 tF8;                // 0x0F8
    bool b120;                              // 0x120

    Settings_141356CD0& operator=(const Settings_141356CD0& t);
};

// Copies the settings: the name, the six callbacks and the flag.
// 0x0000000141356CD0
Settings_141356CD0& Settings_141356CD0::operator=(const Settings_141356CD0& t)
{
    n00 = t.n00;
    n04 = t.n04;
    tName = t.tName;
    t30 = t.t30;
    t58 = t.t58;
    t80 = t.t80;
    tA8 = t.tA8;
    tD0 = t.tD0;
    tF8 = t.tF8;
    b120 = t.b120;
    return *this;
}
