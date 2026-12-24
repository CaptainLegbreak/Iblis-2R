struct Widget;struct Timer_14060AEF0;
Widget* sub_00000001401A0FC0(); // 0x00000001401A0FC0
void sub_000000014060AEF0(Timer_14060AEF0*); // 0x000000014060AEF0
extern char g_0000000141DCF25F; // 0x0000000141DCF25F
extern unsigned char g_0000000141DEBB2D; // 0x0000000141DEBB2D
struct SelectionWidget_1405EDCB0;
struct SelectionVtbl_1405EDCB0 {void* slots[12];void (*OnActivate)(SelectionWidget_1405EDCB0*);void (*OnDeactivate)(SelectionWidget_1405EDCB0*);void (*OnRelatedDeactivate)(SelectionWidget_1405EDCB0*);};
struct SelectionWidget_1405EDCB0 {SelectionVtbl_1405EDCB0* pVtbl;};
struct SelectionGroup_1405EDCB0 {bool bEnabled;SelectionWidget_1405EDCB0* pActive;SelectionWidget_1405EDCB0* pRelated;};
// Transitions the active/related widgets, notifying changed selections and restarting the hover timer.
// 0x00000001405EDCB0
void sub_00000001405EDCB0(SelectionGroup_1405EDCB0* p,SelectionWidget_1405EDCB0* active,SelectionWidget_1405EDCB0* related) {
 SelectionWidget_1405EDCB0* oldActive=p->pActive;SelectionWidget_1405EDCB0* oldRelated=p->pRelated;
 if(p->bEnabled) {
  p->pActive=nullptr;p->pRelated=nullptr;
  if(related!=oldRelated && oldRelated)oldRelated->pVtbl->OnRelatedDeactivate(oldRelated);
  if(active!=oldActive && oldActive)oldActive->pVtbl->OnDeactivate(oldActive);
 }
 p->pActive=active;p->pRelated=related;
 if(p->bEnabled) {
  if(related!=oldRelated && related) {
   related->pVtbl->OnDeactivate(related);
   if(g_0000000141DCF25F && !g_0000000141DEBB2D) {Widget* timer=sub_00000001401A0FC0();if(timer)sub_000000014060AEF0((Timer_14060AEF0*)timer);}
  }
  if(active!=oldActive && active)active->pVtbl->OnActivate(active);
 }
}
