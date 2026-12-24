// Removes the element at an index: swaps the last element into a default record, swaps that into the slot, and drops the last one.
struct Resource_1405D3480
{
    void Release();   // 0x00000001405D3480
};

struct Value_1405A7020;
void sub_00000001406FFCC0(Value_1405A7020* pValue);   // 0x00000001406FFCC0

struct Record_1405B0900;
void sub_00000001405B0900(Record_1405B0900& a, Record_1405B0900& b);   // 0x00000001405B0900
struct Element_1405AF7A0;
void sub_00000001405B0880(Element_1405AF7A0* pElement);   // 0x00000001405B0880

struct Ref_1405ADAB0
{
    Resource_1405D3480* p = nullptr;

    void Reset()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
    ~Ref_1405ADAB0()
    {
        if (p)
            p->Release();
    }
};

struct Body_1405ADAB0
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

struct Record_1405ADAB0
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
    Ref_1405ADAB0 tRef;                                         // 0x50
    unsigned short wFirst = 0;                                  // 0x58
    short nType = 0;                                            // 0x5A
    Body_1405ADAB0 tBody;                                       // 0x5C

    ~Record_1405ADAB0()
    {
        tRef.Reset();
        switch (nType)
        {
        case 3:
            if (tBody.nBC >= 4 && tBody.nC0 >= 4)
                sub_00000001406FFCC0((Value_1405A7020*)tBody.aValue90);
            break;
        case 4:
            if (tBody.nB4 >= 4 && tBody.nB8 >= 4)
                sub_00000001406FFCC0((Value_1405A7020*)tBody.aValue88);
            break;
        }
    }
};

struct Owner_1405ADAB0
{
    char unk0x00[0x38];
    Record_1405ADAB0* pBegin;               // 0x38
    Record_1405ADAB0* pEnd;                 // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x00000001405ADAB0
void Owner_1405ADAB0::RemoveAt(unsigned long long nIndex)
{
    Record_1405ADAB0 tLast{};
    sub_00000001405B0900((Record_1405B0900&)tLast, (Record_1405B0900&)pEnd[-1]);
    sub_00000001405B0900((Record_1405B0900&)pBegin[nIndex], (Record_1405B0900&)tLast);
    sub_00000001405B0880((Element_1405AF7A0*)&pEnd[-1]);
    --pEnd;
}
