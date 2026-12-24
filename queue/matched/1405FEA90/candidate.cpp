struct IAllocator_415AEB00;
struct Items_00000001405F7690 { void** ppData; unsigned long long nCount; unsigned long long nCapacity:63; unsigned long long bNotOwned:1; };
struct Object_1405F8A90;
struct Children_00000001405F7690 { Object_1405F8A90** ppData; unsigned long long nCount; unsigned long long nCapacity:63; unsigned long long bNotOwned:1; };
struct Object_00000001405F7690 {
    const void* pVtbl; Items_00000001405F7690 tItems; char aUnknown20[0x38]; Children_00000001405F7690 tChildren;
    Object_00000001405F7690::~Object_00000001405F7690(); // 0x00000001405F7690
};
struct sub_000000014005CC00_Handle { void* pHandle; void* pUnk08; long long nId; };
void sub_000000014005CC00(sub_000000014005CC00_Handle*); // 0x000000014005CC00
struct String_1400357E0 { char* pData; unsigned long long nSize,nCapacity; char aBuffer[16]; ~String_1400357E0() { sub_000000014005CC00((sub_000000014005CC00_Handle*)this); } };
struct Widget_1405FEA90 : Object_00000001405F7690 { char aUnknown70[0x20]; String_1400357E0 aNames[5]; void* pUnknown158; void* pOwner; ~Widget_1405FEA90(); };
struct WidgetVtbl_1405FEA90 { void* slots[13]; void (*OnDeactivate)(Widget_1405FEA90*); void (*OnRelatedDeactivate)(Widget_1405FEA90*); };
struct PanelGroup {
    char unknown000[0x168]; bool bFirstEnabled; char pad169[7]; Widget_1405FEA90* pFirst; Widget_1405FEA90* pFirstRelated;
    bool bSecondEnabled; char pad181[7]; Widget_1405FEA90* pSecond; Widget_1405FEA90* selected; Widget_1405FEA90* pCapture;
};
struct UI { char _unk0x00[0xB8]; bool pending,bEnabled; char _unk0xBA[0x16]; PanelGroup* group; bool bD8,bD9,bDirty; };
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern const char g_0000000141651E30[]; // 0x0000000141651E30
// non-original: volatile active-selection reads preserve the separately observed compare and callback snapshot loads.
__forceinline void ClearSelection(const bool& bEnabled,Widget_1405FEA90* volatile& pActive,Widget_1405FEA90*& pRelated) {
    Widget_1405FEA90* pOld=pActive;
    Widget_1405FEA90* pOther=pRelated;
    if(bEnabled) {
        pActive=nullptr;pRelated=nullptr;
        if(pOther) (*(WidgetVtbl_1405FEA90**)pOther)->OnRelatedDeactivate(pOther);
        if(pOld) (*(WidgetVtbl_1405FEA90**)pOld)->OnDeactivate(pOld);
    }
    pActive=nullptr;pRelated=nullptr;
}
// Detaches widget selections, releases five strings in reverse order, then destroys the base object.
// 0x00000001405FEA90
Widget_1405FEA90::~Widget_1405FEA90() {
    Widget_1405FEA90* pThis=this;
    pThis->pVtbl=g_0000000141651E30;
    PanelGroup* pGroup=g_0000000141E076A8->group;
    if(pGroup->pSecond==pThis) { ClearSelection(pGroup->bSecondEnabled,pGroup->pSecond,pGroup->selected); pGroup->pCapture=nullptr; }
    else if(pGroup->pCapture==pThis) pGroup->pCapture=nullptr;
    if(pGroup->pFirst==pThis) ClearSelection(pGroup->bFirstEnabled,pGroup->pFirst,pGroup->pFirstRelated);
    pThis->pOwner=nullptr;
}
