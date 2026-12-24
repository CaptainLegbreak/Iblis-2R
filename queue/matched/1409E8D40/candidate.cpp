// Binds constant buffers for the compute stage: each binding's buffer is uploaded first (its static buffer when it
// has no CPU copy), then set through CSSetConstantBuffers; with the 11.1 context the bindings' first-constant and
// constant-count ranges are uploaded into the shared buffer and set through CSSetConstantBuffers1.
struct ID3D11Buffer_1409E8D40;

struct UploadBuffer_1409E8D40
{
    char unk0x00[0x08];
    ID3D11Buffer_1409E8D40* pStatic;            // 0x08
    char unk0x10[0x18 - 0x10];
    char* pData;                                // 0x18
};

struct ID3D11DeviceContext_1409E8D40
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
    virtual void CSSetConstantBuffers(unsigned int nStartSlot, unsigned int nNumBuffers, ID3D11Buffer_1409E8D40* const* ppBuffers);   // slot 71
};

struct ID3D11DeviceContext1_1409E8D40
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
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void CSSetConstantBuffers1(unsigned int nStartSlot, unsigned int nNumBuffers, ID3D11Buffer_1409E8D40* const* ppBuffers,
        const unsigned int* pFirstConstant, const unsigned int* pNumConstants);   // slot 124
};

struct CmdQueue_1409E8D40
{
    char unk0x00[0x20];
    ID3D11DeviceContext_1409E8D40* pContext;    // 0x20
    ID3D11DeviceContext1_1409E8D40* pContext1;  // 0x28

    ID3D11Buffer_1409E8D40* Upload(UploadBuffer_1409E8D40* pBuffer, unsigned int nSlot, unsigned int nOffset, unsigned int nSize);   // 0x00000001409E4540
    ID3D11Buffer_1409E8D40* UploadConstants(UploadBuffer_1409E8D40* pBuffer, unsigned int nKey, unsigned int nOffset, unsigned int nSize);   // 0x00000001409E4770
};

struct Binding_1409E8D40
{
    UploadBuffer_1409E8D40* pBuffer;            // 0x00
    unsigned int nOffset;                       // 0x08: in 16-byte constants
    unsigned int nSize;                         // 0x0C: in 16-byte constants
};

template <void (ID3D11DeviceContext_1409E8D40::*pfnSet)(unsigned int, unsigned int, ID3D11Buffer_1409E8D40* const*),
          void (ID3D11DeviceContext1_1409E8D40::*pfnSet1)(unsigned int, unsigned int, ID3D11Buffer_1409E8D40* const*, const unsigned int*, const unsigned int*)>
void SetConstantBuffers_1409E8D40(const bool* pUse11_1, CmdQueue_1409E8D40* pQueue, unsigned int nStartSlot, unsigned int nCount, const Binding_1409E8D40* pBindings)
{
    if (!*pUse11_1)
    {
        ID3D11Buffer_1409E8D40* apBuffers[14];
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Binding_1409E8D40& tBinding = pBindings[i];
            ID3D11Buffer_1409E8D40* pResult = nullptr;
            if (UploadBuffer_1409E8D40* pBuffer = tBinding.pBuffer)
            {
                pResult = pBuffer->pStatic;
                if (pBuffer->pData)
                {
                    unsigned int nSize = tBinding.nSize << 4;
                    unsigned int nKey = ((nSize | 0x7000000) >> 4) | ((nStartSlot + i) << 16);
                    pResult = pQueue->UploadConstants(pBuffer, nKey, tBinding.nOffset << 4, nSize);
                }
            }
            apBuffers[i] = pResult;
        }
        (pQueue->pContext->*pfnSet)(nStartSlot, nCount, apBuffers);
    }
    else
    {
        ID3D11Buffer_1409E8D40* apBuffers[14];
        unsigned int anFirst[14];
        unsigned int anCount[14];
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Binding_1409E8D40& tBinding = pBindings[i];
            apBuffers[i] = pQueue->Upload(tBinding.pBuffer, 4, tBinding.nOffset << 4, tBinding.nSize << 4);
            anFirst[i] = tBinding.nOffset;
            anCount[i] = tBinding.nSize;
        }
        (pQueue->pContext1->*pfnSet1)(nStartSlot, nCount, apBuffers, anFirst, anCount);
    }
}

// 0x00000001409E8D40
void sub_00000001409E8D40(const bool* pUse11_1, CmdQueue_1409E8D40* pQueue, unsigned int nStartSlot, unsigned int nCount, const Binding_1409E8D40* pBindings)
{
    SetConstantBuffers_1409E8D40<&ID3D11DeviceContext_1409E8D40::CSSetConstantBuffers, &ID3D11DeviceContext1_1409E8D40::CSSetConstantBuffers1>(
        pUse11_1, pQueue, nStartSlot, nCount, pBindings);
}
