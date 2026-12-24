
## 2r-lanes0406-esk (esk), 2026-12-16 20:53:03

Original-image compatibility: authenticated original88ea via guarded runner; recovered and absent image pages excluded. Fresh batch source review in progress.

Selection and cached-position update reconstructed from the leaf body. Pure structured selection has a constant-propagated active-value branch; original retains a common selected-state memory comparison. Marked volatility probes on selected/second were diagnostic and removed. Coordinates loaded before branch increased register pressure; late offset reads avoid saved-register spills but differ from original scheduling. About12 compiles, family now flat; need actual class/helper source context. Full honest handoff below.
```cpp
struct Widget_1405FE410;
struct Selection_1405FE410 {char pad[0x178];Widget_1405FE410* active;char gap[0x10];Widget_1405FE410* hover;};
struct UI {char unknown00[0xB8];bool pending,bEnabled;char gapBA[0x16];Selection_1405FE410* selection;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct Optional_1405FE410 {int value;bool present;};
struct Widget_1405FE410 {char pad0[0x579];bool enabled,overrideEnabled;char pad57B[0x95];int selected;char pad614[0xD4];int first;int second;int activeValue,overrideValue;char pad6F8[0x90];int x,y;char pad790[0x1B8];int deltaX,deltaY,baseX,baseY;char pad958[0x68];int offsetX,offsetY;
 int Select(int a,int b){if(overrideEnabled && overrideValue>=0)return overrideValue;if(enabled && g_0000000141E076A8->selection->active==this)return b;if(g_0000000141E076A8->selection->hover==this || g_0000000141E076A8->selection->active==this){if(activeValue>=0)return activeValue;}return a;}
};
// Updates selectable widget state and its cached position, consuming both optional overrides.
// 0x00000001405FE410
void sub_00000001405FE410(Widget_1405FE410* p,int a,int b,Optional_1405FE410* c,Optional_1405FE410* d){p->first=a;p->second=b;if(c->present)p->activeValue=c->value;if(d->present)p->overrideValue=d->value;p->selected=p->Select(a,b);int y=p->baseY,x=p->baseX;int ox=p->offsetX,oy=p->offsetY;if(p->selected==p->second){y+=p->deltaY;x+=p->deltaX;}p->x=ox+x;p->y=oy+y;c->present=false;d->present=false;}

```
