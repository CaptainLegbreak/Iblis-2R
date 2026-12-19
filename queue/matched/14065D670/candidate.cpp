struct Widget;struct Timer_14067A890;
Widget* sub_00000001401E3850(); // 0x00000001401E3850
void sub_000000014067A890(Timer_14067A890*); // 0x000000014067A890
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7
extern unsigned char g_0000000141EDADCD; // 0x0000000141EDADCD
struct SelectionWidget_14065D670;
struct SelectionVtbl_14065D670 {void* slots[12];void (*OnActivate)(SelectionWidget_14065D670*);void (*OnDeactivate)(SelectionWidget_14065D670*);void (*OnRelatedDeactivate)(SelectionWidget_14065D670*);};
struct SelectionWidget_14065D670 {SelectionVtbl_14065D670* pVtbl;};
struct SelectionGroup_14065D670 {bool bEnabled;SelectionWidget_14065D670* pActive;SelectionWidget_14065D670* pRelated;};
// Transitions the active/related widgets, notifying changed selections and restarting the hover timer.
// 0x000000014065D670
void sub_000000014065D670(SelectionGroup_14065D670* p,SelectionWidget_14065D670* active,SelectionWidget_14065D670* related) {
 SelectionWidget_14065D670* oldActive=p->pActive;SelectionWidget_14065D670* oldRelated=p->pRelated;
 if(p->bEnabled) {
  p->pActive=nullptr;p->pRelated=nullptr;
  if(related!=oldRelated && oldRelated)oldRelated->pVtbl->OnRelatedDeactivate(oldRelated);
  if(active!=oldActive && oldActive)oldActive->pVtbl->OnDeactivate(oldActive);
 }
 p->pActive=active;p->pRelated=related;
 if(p->bEnabled) {
  if(related!=oldRelated && related) {
   related->pVtbl->OnDeactivate(related);
   if(g_0000000141EBE4B7 && !g_0000000141EDADCD) {Widget* timer=sub_00000001401E3850();if(timer)sub_000000014067A890((Timer_14067A890*)timer);}
  }
  if(active!=oldActive && active)active->pVtbl->OnActivate(active);
 }
}
