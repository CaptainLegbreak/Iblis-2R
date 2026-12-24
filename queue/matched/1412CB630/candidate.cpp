struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& operator=(const String_1400357E0& t) { return assign(t.pData, t.nSize); }
};
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412CB630
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412CB630
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_1412CB630* Get() const
    {
        return bHeap ? reinterpret_cast<Target_1412CB630*>(aWords[0] & ~1ull) : reinterpret_cast<Target_1412CB630*>(const_cast<Callback_1412CB630*>(this));
    }
    void Reset()
    {
        if (Target_1412CB630* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    bool IsEmpty() const { return (*reinterpret_cast<const unsigned char*>(aWords) & 1) && !(aWords[0] & ~1ull); }
    Callback_1412CB630() {}
    Callback_1412CB630(const Callback_1412CB630& t)
    {
        aWords[0] = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Callback_1412CB630*>(&t)));
    }
    Callback_1412CB630(Callback_1412CB630&& t)
    {
        sub_000000014007FF80(aWords, t.aWords);
    }
    Callback_1412CB630& operator=(const Callback_1412CB630& t)
    {
        if (&t != this)
        {
            Reset();
            sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Callback_1412CB630*>(&t)));
        }
        return *this;
    }
};
struct Settings_1412CB630
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    String_1400357E0 tName;                 // 0x008
    Callback_1412CB630 t30;                // 0x030
    Callback_1412CB630 t58;                // 0x058
    Callback_1412CB630 t80;                // 0x080
    Callback_1412CB630 tA8;                // 0x0A8
    Callback_1412CB630 tD0;                // 0x0D0
    Callback_1412CB630 tF8;                // 0x0F8
    bool b120;                              // 0x120

    Settings_1412CB630& operator=(const Settings_1412CB630& t);
};

// Copies the settings: the name, the six callbacks and the flag.
// 0x00000001412CB630
Settings_1412CB630& Settings_1412CB630::operator=(const Settings_1412CB630& t)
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
