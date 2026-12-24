// Source by chat 2r-8hy5 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct D3D12_STREAM_OUTPUT_BUFFER_VIEW_1409C1DF0
{
    unsigned long long BufferLocation;
    unsigned long long SizeInBytes;
    unsigned long long BufferFilledSizeLocation;
};

// The command list's methods up to SOSetTargets (slot 45, d3d12.h order).
struct CommandList_1409C1DF0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void __stdcall SOSetTargets(unsigned int StartSlot, unsigned int NumViews, const D3D12_STREAM_OUTPUT_BUFFER_VIEW_1409C1DF0* pViews);
};

struct Buffer_1409C1DF0
{
    char pad00[0x10];
    unsigned long long nGpuAddress;         // 0x10
};

struct Counters_1409C1DF0
{
    char pad000[0xB60];
    unsigned long long nFilledSizeAddress;  // 0xB60
};

struct Context_1409C1DF0
{
    char pad00[0x28];
    Counters_1409C1DF0* pCounters;          // 0x28
    CommandList_1409C1DF0* pCommandList;    // 0x30
};

// Binds the stream-output targets: each buffer (or none) at its offset, with its size and the shared filled-size
// counter.
// 0x00000001409C1DF0
void sub_00000001409C1DF0(Context_1409C1DF0* pThis, unsigned int nCount, Buffer_1409C1DF0** ppBuffers, const unsigned int* pOffsets, const unsigned int* pSizes)
{ D3D12_STREAM_OUTPUT_BUFFER_VIEW_1409C1DF0 aViews[4];
  for (unsigned int i = 0; i < nCount; ++i) { Buffer_1409C1DF0* p = ppBuffers[i]; unsigned long long a = p ? p->nGpuAddress + pOffsets[i] : 0;
    D3D12_STREAM_OUTPUT_BUFFER_VIEW_1409C1DF0& v = aViews[i]; v.BufferLocation = a; v.SizeInBytes = pSizes[i]; v.BufferFilledSizeLocation = pThis->pCounters->nFilledSizeAddress; }
  pThis->pCommandList->SOSetTargets(0, nCount, aViews); }
