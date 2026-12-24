// iblis: std:c++17
struct Instance_14152C930
{
    char _unk0x00[0x1C8];
    char tTemplate[8];                     // 0x1E0
};

Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Array_1402811F0;
struct Entry_140280AE0;
void sub_00000001402811F0(Array_1402811F0* pArray, void* const& pValue);   // 0x00000001402811F0

struct Device_140951E40
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28();
    virtual void Create(void* pResult, void* pTemplate, Entry_140280AE0** ppEntry);   // slot 29 (+0xE8)
};

struct Context_140951E40
{
    char _unk0x00[0x10];
    Device_140951E40* pDevice;             // 0x10
};

struct Slot_140951E40
{
    char aData[0x38];
};

struct Pools_140951E40
{
    char _unk0x00[0x1C0];
    Slot_140951E40 aPools[3];              // 0x1C0

    void Fill(Context_140951E40* pContext, int nPool)
    {
        for (int j = 0; j < 4; ++j)
        {
            Device_140951E40* pDevice = pContext->pDevice;
            void* pResult;
            Entry_140280AE0* pEntry;
            pDevice->Create(&pResult, sub_00000001407EA880()->tTemplate, &pEntry);
            sub_00000001402811F0((Array_1402811F0*)&aPools[nPool], *(void*const*)(&pEntry));
        }
    }
};

// Creates four entries from the shared template for each of the three pools and adds them to the pool's list.
// 0x0000000140951E40
void sub_0000000140951E40(Pools_140951E40* pPools, Context_140951E40* pContext)
{
    for (int i = 0; (unsigned int)i < 3; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            Device_140951E40* pDevice = pContext->pDevice;
            void* pResult;
            Entry_140280AE0* pEntry;
            pDevice->Create(&pResult, sub_00000001407EA880()->tTemplate, &pEntry);
            sub_00000001402811F0((Array_1402811F0*)&pPools->aPools[i], *(void*const*)(&pEntry));
        }
    }
}
