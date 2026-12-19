struct IAllocator_415AEB00;
struct Items_0000000140666FD0 { void** ppData; unsigned long long nCount; unsigned long long nCapacity:63; unsigned long long bNotOwned:1; };
struct Object_1406683D0;
struct Children_0000000140666FD0 { Object_1406683D0** ppData; unsigned long long nCount; unsigned long long nCapacity:63; unsigned long long bNotOwned:1; };
struct Object_0000000140666FD0 {
    const void* pVtbl; Items_0000000140666FD0 tItems; char aUnknown20[0x38]; Children_0000000140666FD0 tChildren;
    Object_0000000140666FD0::~Object_0000000140666FD0(); // 0x0000000140666FD0
};
struct sub_000000014005CBF0_Handle { void* pHandle; void* pUnk08; long long nId; };
void sub_000000014005CBF0(sub_000000014005CBF0_Handle*); // 0x000000014005CBF0
struct String_140035890 { char* pData; unsigned long long nSize,nCapacity; char aBuffer[16]; ~String_140035890() { sub_000000014005CBF0((sub_000000014005CBF0_Handle*)this); } };
struct Widget_14066E3D0 : Object_0000000140666FD0 { char aUnknown70[0x20]; String_140035890 aNames[5]; void* pUnknown158; void* pOwner; ~Widget_14066E3D0(); };
struct WidgetVtbl_14066E3D0 { void* slots[13]; void (*OnDeactivate)(Widget_14066E3D0*); void (*OnRelatedDeactivate)(Widget_14066E3D0*); };
struct PanelGroup {
    char unknown000[0x168]; bool bFirstEnabled; char pad169[7]; Widget_14066E3D0* pFirst; Widget_14066E3D0* pFirstRelated;
    bool bSecondEnabled; char pad181[7]; Widget_14066E3D0* pSecond; Widget_14066E3D0* selected; Widget_14066E3D0* pCapture;
};
struct UI { char _unk0x00[0xB8]; bool pending,bEnabled; char _unk0xBA[0x16]; PanelGroup* group; bool bD8,bD9,bDirty; };
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern const char g_000000014173EAC0[]; // 0x000000014173EAC0
// non-original: volatile active-selection reads preserve the separately observed compare and callback snapshot loads.
__forceinline void ClearSelection(const bool& bEnabled,Widget_14066E3D0* volatile& pActive,Widget_14066E3D0*& pRelated) {
    Widget_14066E3D0* pOld=pActive;
    Widget_14066E3D0* pOther=pRelated;
    if(bEnabled) {
        pActive=nullptr;pRelated=nullptr;
        if(pOther) (*(WidgetVtbl_14066E3D0**)pOther)->OnRelatedDeactivate(pOther);
        if(pOld) (*(WidgetVtbl_14066E3D0**)pOld)->OnDeactivate(pOld);
    }
    pActive=nullptr;pRelated=nullptr;
}
// Detaches widget selections, releases five strings in reverse order, then destroys the base object.
// 0x000000014066E3D0
Widget_14066E3D0::~Widget_14066E3D0() {
    Widget_14066E3D0* pThis=this;
    pThis->pVtbl=g_000000014173EAC0;
    PanelGroup* pGroup=g_0000000141EF6910->group;
    if(pGroup->pSecond==pThis) { ClearSelection(pGroup->bSecondEnabled,pGroup->pSecond,pGroup->selected); pGroup->pCapture=nullptr; }
    else if(pGroup->pCapture==pThis) pGroup->pCapture=nullptr;
    if(pGroup->pFirst==pThis) ClearSelection(pGroup->bFirstEnabled,pGroup->pFirst,pGroup->pFirstRelated);
    pThis->pOwner=nullptr;
}
