// Destroys ten callables held in a row, last first.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Handler_1407D6BD0
{
    virtual void Destroy(int nFlags);
};

struct Function_1407D6BD0
{
    unsigned long long nTag;                // 0x00
    void* aCapture[4];                      // 0x08

    __forceinline ~Function_1407D6BD0()
    {
        Handler_1407D6BD0* pHandler = (*(const unsigned char*)&nTag & 1) ? (Handler_1407D6BD0*)(nTag & ~1ULL) : (Handler_1407D6BD0*)this;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Callbacks_1407D6BD0
{
    Function_1407D6BD0 tCallback0;         // 0x0
    Function_1407D6BD0 tCallback1;         // 0x28
    Function_1407D6BD0 tCallback2;         // 0x50
    Function_1407D6BD0 tCallback3;         // 0x78
    Function_1407D6BD0 tCallback4;         // 0xA0
    Function_1407D6BD0 tCallback5;         // 0xC8
    Function_1407D6BD0 tCallback6;         // 0xF0
    Function_1407D6BD0 tCallback7;         // 0x118
    Function_1407D6BD0 tCallback8;         // 0x140
    Function_1407D6BD0 tCallback9;         // 0x168

    ~Callbacks_1407D6BD0();
};

// 0x00000001407D6BD0
Callbacks_1407D6BD0::~Callbacks_1407D6BD0()
{
}
