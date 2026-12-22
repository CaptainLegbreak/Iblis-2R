struct Resource_140A2F2A0
{
    void* p00;
    void* pData;                            // 0x08
};

// A GPU buffer: its base address, and the resource that tracks its use.
struct Buffer_140A308E0
{
    char _unk0x00[0x10];
    unsigned long long nAddress;            // 0x10
    char _unk0x18[0x60 - 0x18];
    Resource_140A2F2A0* pResource;          // 0x60
};

// What the caller binds: four buffers, each with an offset and its sizes, then three counts.
struct Binding_140A308E0
{
    Buffer_140A308E0* pFirst;               // 0x00
    unsigned int nFirstOffset;              // 0x08
    unsigned int nFirstSize;                // 0x0C
    Buffer_140A308E0* pSecond;              // 0x10
    unsigned int nSecondOffset;             // 0x18
    unsigned int nSecondSize;               // 0x1C
    unsigned int nSecondStride;             // 0x20
    Buffer_140A308E0* pThird;               // 0x28
    unsigned int nThirdOffset;              // 0x30
    unsigned int nThirdSize;                // 0x34
    unsigned int nThirdStride;              // 0x38
    Buffer_140A308E0* pFourth;              // 0x40
    unsigned int nFourthOffset;             // 0x48
    unsigned int nFourthSize;               // 0x4C
    unsigned int nFourthStride;             // 0x50
    unsigned int nA;                        // 0x54
    unsigned int nB;                        // 0x58
    unsigned int nC;                        // 0x5C
};

// The same binding as the device takes it: addresses and 64-bit sizes.
struct BindingDesc_140A308E0
{
    unsigned long long nFirstAddress;       // 0x00
    unsigned long long nFirstSize;          // 0x08
    unsigned long long nSecondAddress;      // 0x10
    unsigned long long nSecondSize;         // 0x18
    unsigned long long nSecondStride;       // 0x20
    unsigned long long nThirdAddress;       // 0x28
    unsigned long long nThirdSize;          // 0x30
    unsigned long long nThirdStride;        // 0x38
    unsigned long long nFourthAddress;      // 0x40
    unsigned long long nFourthSize;         // 0x48
    unsigned long long nFourthStride;       // 0x50
    unsigned int nA;                        // 0x58
    unsigned int nB;                        // 0x5C
    unsigned int nC;                        // 0x60
};

struct Device_140A308E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Bind(BindingDesc_140A308E0* pDesc);   // slot 76 (+0x260)
};

void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pResource);   // 0x0000000140A1EA30

void sub_0000000140A377A0(char* pContext);   // 0x0000000140A377A0

// The binding interface of a context, 0x20 bytes into it.
struct Binder_140A308E0
{
    char _unk0x00[0x38];
    void* pTracker;            // 0x38
    char _unk0x40[0x60 - 0x40];
    Device_140A308E0* pDevice;              // 0x60

    __forceinline void Track(Buffer_140A308E0* pBuffer)
    {
        Resource_140A2F2A0* pResource = pBuffer->pResource;
        if (pResource && pResource->pData)
            sub_0000000140A1EA30(pTracker, pResource);
    }
    void sub_0000000140A308E0(const Binding_140A308E0* pBinding);
};

// Binds four buffers on the device (the fourth is optional) and marks each one's resource as used.
// 0x0000000140A308E0
void Binder_140A308E0::sub_0000000140A308E0(const Binding_140A308E0* pBinding)
{
    sub_0000000140A377A0(reinterpret_cast<char*>(this) - 0x20);
    Buffer_140A308E0* pFirst = pBinding->pFirst;
    Buffer_140A308E0* pSecond = pBinding->pSecond;
    Buffer_140A308E0* pThird = pBinding->pThird;
    Buffer_140A308E0* pFourth = pBinding->pFourth;
    BindingDesc_140A308E0 tDesc = {};
    tDesc.nFirstAddress = pFirst->nAddress + pBinding->nFirstOffset;
    tDesc.nFirstSize = pBinding->nFirstSize;
    tDesc.nSecondAddress = pSecond->nAddress + pBinding->nSecondOffset;
    tDesc.nSecondSize = pBinding->nSecondSize;
    tDesc.nSecondStride = pBinding->nSecondStride;
    tDesc.nThirdAddress = pThird->nAddress + pBinding->nThirdOffset;
    tDesc.nThirdSize = pBinding->nThirdSize;
    tDesc.nThirdStride = pBinding->nThirdStride;
    if (pFourth)
    {
        tDesc.nFourthAddress = pFourth->nAddress + pBinding->nFourthOffset;
        tDesc.nFourthSize = pBinding->nFourthSize;
        tDesc.nFourthStride = pBinding->nFourthStride;
    }
    tDesc.nA = pBinding->nA;
    tDesc.nB = pBinding->nB;
    tDesc.nC = pBinding->nC;
    pDevice->Bind(&tDesc);
    if (pFourth)
        Track(pFourth);
    Track(pFirst);
    Track(pSecond);
    Track(pThird);
}
