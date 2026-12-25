// iblis: std:c++17
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: pData is the buffer below
    char aBuffer[16];                       // 0x18

    String_1400357E0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
};
template <class T> struct Array_1402EAAF0
{
    T* pData = nullptr;                     // 0x00
    unsigned long long nCount = 0;          // 0x08
    unsigned long long nCapacity = 0;       // 0x10
};
struct Account_1402E8AC0
{
    bool bValid;                            // 0x00
    Array_1402EAAF0<void> tIds;             // 0x08
    String_1400357E0 sFirst;                // 0x20
    String_1400357E0 sSecond;               // 0x48
    String_1400357E0 sThird;                // 0x70

    Account_1402E8AC0() : bValid(false) {}
};
struct EntryList_1402EA340
{
    Array_1402EAAF0<void> tItems;           // 0x000
    char unk0x018[0x118];
};
struct sub_00000001402EACE0_Value
{
    int nA;                                 // 0x00
    int nB;                                 // 0x04
    int nC;                                 // 0x08
    int unk0x0C;

    sub_00000001402EACE0_Value();   // 0x00000001402EACE0
};
struct ClientQueue
{
    char unk0x00[0x18];
    Array_1402EAAF0<int> a18;               // 0x18
    Array_1402EAAF0<int> a30;               // 0x30
    Array_1402EAAF0<int> a48;               // 0x48
    Array_1402EAAF0<int> a60;               // 0x60
};
struct Table_1402EAAF0
{
    unsigned long long nBuckets;            // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_1402EAAF0() { nCount = 0; pBuckets = nullptr; nBuckets = 8; fMaxLoad = 1.0f; }
};
struct D2ClientStrc
{
    char unk0x000[0x90];
    String_1400357E0 sName;                 // 0x090
    Account_1402E8AC0 tAccount;             // 0x0B8
    EntryList_1402EA340 tEntries;           // 0x150
    Array_1402EAAF0<void> t280;             // 0x280
    char unk0x298[0x5A8 - 0x298];
    sub_00000001402EACE0_Value a5A8[6];     // 0x5A8
    char unk0x608[0x6B8 - 0x608];
    ClientQueue tTrade;                     // 0x6B8
    Array_1402EAAF0<void> t730;             // 0x730
    Array_1402EAAF0<void> t748;             // 0x748
    char unk0x760[0x980 - 0x760];
    Array_1402EAAF0<void> t980;             // 0x980
    int n998;                               // 0x998
    int a99C[10] = {};                      // 0x99C
    int n9C4;                               // 0x9C4
    Table_1402EAAF0 t9C8;                   // 0x9C8

    D2ClientStrc();
};

// Makes an empty record of a client.
// 0x00000001402EAAF0
D2ClientStrc::D2ClientStrc() : n9C4(0)
{
}
