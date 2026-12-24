#include "D2Assert.h"

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct ErrorInfo_140A5D8A0
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
    ErrorInfo_140A5D8A0() : nKind(0), nFlag(0), nValue(0) {}
};

struct Guard_140A5D8A0
{
    _RTL_SRWLOCK* pLock;
    Guard_140A5D8A0(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Guard_140A5D8A0() { ReleaseSRWLockExclusive(pLock); }
};

struct Allocator_140A5D8A0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual long Reset();
};

struct CommandList_140A5D8A0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9();
    virtual long Reset(Allocator_140A5D8A0* pAllocator, void* pInitialState);
};

struct Presenter_140A5D8A0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual long Present(void* p1, void* p2, void* p3, int nFlag);
};

struct FrameObj_140A5D8A0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual int GetIndex();
};

struct PresentInfo_140A5D8A0;
struct Instance_140A5D8A0
{
    ErrorInfo_140A5D8A0 sub_0000000140A19500(PresentInfo_140A5D8A0* pInfo);   // 0x0000000140A19500
};
struct DeviceSub_140A5D8A0
{
    char pad00[0x20];
    Instance_140A5D8A0* pInstance;          // 0x20
};
struct Device_140A5D8A0
{
    char pad00[0x30];
    DeviceSub_140A5D8A0* pSub;              // 0x30
    ErrorInfo_140A5D8A0 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
};

struct Entry_140A5D8A0
{
    void* pAt00;                            // 0x00
    char pad08[0xF8];
    Allocator_140A5D8A0* pAllocator;        // 0x100
    char pad108[0x08];
};

struct Frame_140A5D8A0
{
    char pad00[0x08];
    char tPresentInfo[0x08];                // 0x08
    void* pAt10;                            // 0x10
    char pad18[0x10];
    FrameObj_140A5D8A0* pAt28;              // 0x28
    char pad30[0x28];
    int nFlag;                              // 0x58
    char pad5C[0x3C];
    CommandList_140A5D8A0* pCommandList;    // 0x98
    unsigned int nIndex;                    // 0xA0
    unsigned int nCount;                    // 0xA4
    char padA8[0x08];
    Entry_140A5D8A0 aEntries[4];            // 0xB0
};

struct CmdQueue_140A5D8A0
{
    char pad00[0x20];
    Device_140A5D8A0* pDevice;              // 0x20
    _RTL_SRWLOCK tLock;                     // 0x28
    char pad30[0x88];
    Presenter_140A5D8A0* pPresenter;        // 0xB8

    ErrorInfo_140A5D8A0 sub_0000000140A39340();   // 0x0000000140A39340
    ErrorInfo_140A5D8A0 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_140A5D8A0 tInfo, const char* szWhat, ...);   // 0x0000000140A15620
    ErrorInfo_140A5D8A0 Present(Frame_140A5D8A0* pFrame);
};

// 0x0000000140A5D8A0
ErrorInfo_140A5D8A0 CmdQueue_140A5D8A0::Present(Frame_140A5D8A0* pFrame)
{
    Guard_140A5D8A0 tGuard(&this->tLock);
    {
        ErrorInfo_140A5D8A0 tResult = sub_0000000140A39340();
        if (tResult.nKind)
            return tResult;
    }
    if (this->pPresenter)
    {
        Entry_140A5D8A0* pEntry = &pFrame->aEntries[pFrame->nIndex];
        long hResult = pEntry->pAllocator->Reset();
        if (hResult < 0)
        {
            ErrorInfo_140A5D8A0 tError = this->pDevice->sub_0000000140A222E0((int)hResult);
            return sub_0000000140A15620(2, "pm_dx12::CmdQueue::Present", tError, "Reset Command Allocator Failed");
        }
        hResult = pFrame->pCommandList->Reset(pEntry->pAllocator, nullptr);
        if (hResult < 0)
        {
            ErrorInfo_140A5D8A0 tError = this->pDevice->sub_0000000140A222E0((int)hResult);
            return sub_0000000140A15620(2, "pm_dx12::CmdQueue::Present", tError, "Reset Command List Failed");
        }
        hResult = this->pPresenter->Present(pFrame->pCommandList, pEntry->pAt00, pFrame->pAt10, pFrame->nFlag != 0);
        if (hResult < 0)
        {
            ErrorInfo_140A5D8A0 tError = this->pDevice->sub_0000000140A222E0((int)hResult);
            return sub_0000000140A15620(2, "pm_dx12::CmdQueue::Present", tError, "Present Failed");
        }
        pFrame->nIndex = (pFrame->nIndex + 1) % pFrame->nCount;
        return ErrorInfo_140A5D8A0();
    }
    else
    {
        ErrorInfo_140A5D8A0 tPresent = this->pDevice->pSub->pInstance->sub_0000000140A19500(
            reinterpret_cast<PresentInfo_140A5D8A0*>(pFrame->tPresentInfo));
        pFrame->nIndex = pFrame->pAt28->GetIndex();
        return tPresent.nKind ? tPresent : ErrorInfo_140A5D8A0();
    }
}
