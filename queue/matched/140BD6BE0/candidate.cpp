// An optional value: the engaged flag is copied first, the value only when engaged.
template <class T> struct Optional_140BD6BE0
{
    T tValue;
    bool bEngaged;

    Optional_140BD6BE0(const Optional_140BD6BE0& o) : bEngaged(o.bEngaged)
    {
        if (bEngaged)
            tValue = o.tValue;
    }
};

struct Record_140BD6BE0
{
    unsigned long long n00;                         // 0x00
    unsigned int n08;                               // 0x08
    unsigned int n0C;                               // 0x0C
    unsigned int n10;                               // 0x10
    unsigned char b14;                              // 0x14
    unsigned char b15;                              // 0x15
    unsigned char b16;                              // 0x16
    unsigned long long n18;                         // 0x18
    unsigned long long n20;                         // 0x20
    unsigned int n28;                               // 0x28
    unsigned int n2C;                               // 0x2C
    unsigned int n30;                               // 0x30
    Optional_140BD6BE0<unsigned long long> o38;     // 0x38
    Optional_140BD6BE0<unsigned long long> o48;     // 0x48
    bool b58;                                       // 0x58
    Optional_140BD6BE0<unsigned long long> o60;     // 0x60
    Optional_140BD6BE0<unsigned long long> o70;     // 0x70
    Optional_140BD6BE0<unsigned long long> o80;     // 0x80

    Record_140BD6BE0(const Record_140BD6BE0& o);
};

// Copy constructor.
// 0x0000000140BD6BE0
Record_140BD6BE0::Record_140BD6BE0(const Record_140BD6BE0& o)
    : n00(o.n00), n08(o.n08), n0C(o.n0C), n10(o.n10), b14(o.b14), b15(o.b15), b16(o.b16), n18(o.n18), n20(o.n20),
      n28(o.n28), n2C(o.n2C), n30(o.n30), o38(o.o38), o48(o.o48), b58(o.b58), o60(o.o60), o70(o.o70), o80(o.o80)
{
}
