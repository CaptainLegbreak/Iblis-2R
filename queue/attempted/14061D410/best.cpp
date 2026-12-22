// Removes the element at an index: swaps the last element into a default record, swaps that into the slot, and drops the last one.
struct Resource_140642DF0
{
    void Release();   // 0x0000000140642DF0
};

struct Value_140616010;
void sub_000000014076F9C0(Value_140616010* pValue);   // 0x000000014076F9C0

struct Record_140620250;
void sub_0000000140620250(Record_140620250& a, Record_140620250& b);   // 0x0000000140620250
struct Element_14061F0F0;
void sub_00000001406201D0(Element_14061F0F0* pElement);   // 0x00000001406201D0

struct Ref_14061D410
{
    Resource_140642DF0* p = nullptr;

    void Reset()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
    ~Ref_14061D410()
    {
        if (p)
            p->Release();
    }
};

struct Body_14061D410
{
    int n5C;                                // 0x5C
    char pad60[0x88 - 0x60];
    char aValue88[0x90 - 0x88];             // 0x88
    char aValue90[0xB4 - 0x90];             // 0x90
    int nB4;                                // 0xB4
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC
    int nC0;                                // 0xC0
    char padC4[0x100 - 0xC4];
};

struct Record_14061D410
{
    long long q00 = 0;                                          // 0x00
    float f08 = 0.6f;                                           // 0x08
    float f0C = 0.0f;                                           // 0x0C
    float a10[4] = { 0.2f, 1.0f, 1.0f, 1.0f };                  // 0x10
    float a20[4] = { 0.0f, 0.0f, 1.0f, 0.0f };                  // 0x20
    float a30[4] = { 0.328084f, 3.402823466e+38f, 10.0f, 0.7f };   // 0x30
    unsigned int n40 = 0xFFFF0001;                              // 0x40
    unsigned int n44 = 0;                                       // 0x44
    unsigned int n48 = 0xFFFF0000;                              // 0x48
    unsigned int n4C = 0xFF000100;                              // 0x4C
    Ref_14061D410 tRef;                                         // 0x50
    unsigned short wFirst = 0;                                  // 0x58
    short nType = 0;                                            // 0x5A
    Body_14061D410 tBody;                                       // 0x5C

    ~Record_14061D410()
    {
        tRef.Reset();
        switch (nType)
        {
        case 3:
            if (tBody.nBC >= 4 && tBody.nC0 >= 4)
                sub_000000014076F9C0((Value_140616010*)tBody.aValue90);
            break;
        case 4:
            if (tBody.nB4 >= 4 && tBody.nB8 >= 4)
                sub_000000014076F9C0((Value_140616010*)tBody.aValue88);
            break;
        }
    }
};

struct Owner_14061D410
{
    char unk0x00[0x38];
    Record_14061D410* pBegin;               // 0x38
    Record_14061D410* pEnd;                 // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014061D410
void Owner_14061D410::RemoveAt(unsigned long long nIndex)
{
    Record_14061D410 tLast{};
    sub_0000000140620250((Record_140620250&)tLast, (Record_140620250&)pEnd[-1]);
    sub_0000000140620250((Record_140620250&)pBegin[nIndex], (Record_140620250&)tLast);
    sub_00000001406201D0((Element_14061F0F0*)&pEnd[-1]);
    --pEnd;
}
