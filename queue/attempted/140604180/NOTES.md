
## 2r-lanes0406-esk (esk), 2026-12-17 03:47:12

# 140604180
Six compiles. Inferred UI input-message dispatcher, FNV prefix seeds, point hit/transform/move tests, selection transition and captured mouse-button handling.353 B native. First actual Point-return model350B loads result via returnedRAX and tailcalls selection; explicit virtual out-parameter351B. Separate original Point and DeferredInit output352B matches operational shapes but event/UI roles remain RBX/RSI vsnativeRBP/RBX (one dispbyte).

FIDELITY REVIEW: the DeferredInit352 B hypothesis assumes uninspected virtual slot90 fully writes both output coordinates. That is NOT proved by this caller, which originally leaves input coordinates in the output home. Reject this as an honest retained base until actual virtual body is recovered. Quarantined local best.cpp outside repository; no best source exported with its misleading length distance. Final faithful357 B initializes output Point from original before call, so a partial-writing virtual target retains original components. Actual reference parameter and equivalent early-return branch inert on352 prior hypothesis. No invented unused formal or dead use. Current verified helper declarations retained; no exact submission.

Faithful source (357 B compiled) follows so the next owner can recover the candidate without relying on rejected length-only best:
```cpp
struct DeferredInit_673A30{};struct Point_673A30{int x,y;Point_673A30(DeferredInit_673A30){}Point_673A30(int a,int b):x(a),y(b){}};
struct Widget{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void invoke(void*);virtual void slot5();virtual void slot6();virtual void slot7();virtual bool Hit(Point_673A30);virtual void slot9();virtual void slot10();virtual void slot11();virtual void slot12();virtual void slot13();virtual void slot14();virtual void slot15();virtual void slot16();virtual bool CanMove(Point_673A30);virtual void Transform(Point_673A30*,Point_673A30);unsigned char reserved[72];bool active;Widget**begin;unsigned long long count;char pad68[0x4E8];Widget*selected;};
void sub_00000001405F7FA0(Widget*,void*); // 0x00000001405F7FA0
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct SelectionWidget_1405EDCB0;struct SelectionGroup_1405EDCB0;
void sub_00000001405EDCB0(SelectionGroup_1405EDCB0*,SelectionWidget_1405EDCB0*,SelectionWidget_1405EDCB0*); // 0x00000001405EDCB0
struct MouseManager_673A30{char pad[0x168];char group[16];Widget*captured;};
struct UI{char pad0[0xB8];bool inputHandled;char padB9[0x17];MouseManager_673A30*mouse;};
extern UI*g_0000000141E076A8; // 0x0000000141E076A8
struct MouseEvent_673A30{int unknown,x,y;};
struct Event_673A30{unsigned long long type,subtype;MouseEvent_673A30*data;};
// Non-original separate input/output Point values retain initialized original coordinates even if the virtual out call updates only part of the result.
// Non-original inferred UI input dispatch; FNV prefix seeds represent already-hashed initial I/M/L/R, retaining actual suffix calls.
// 0x0000000140604180
void sub_0000000140604180(Widget*p,Event_673A30&event){sub_00000001405F7FA0(p,&event);if(event.type!=sub_000000014005FAB0("nputMessage",0xaf64044c86023084ull))return;auto mouseMove=sub_000000014005FAB0("ouseMove",0xaf64004c860229b8ull);auto ui=g_0000000141E076A8;if(event.subtype==mouseMove&&!ui->mouse->captured){const Point_673A30 original(event.data->x,event.data->y);if(p->Hit(original)){Point_673A30 point(original);p->Transform(&point,original);if(p->CanMove(point))sub_00000001405EDCB0((SelectionGroup_1405EDCB0*)g_0000000141E076A8->mouse->group,(SelectionWidget_1405EDCB0*)p->selected,(SelectionWidget_1405EDCB0*)p);}return;}if(event.subtype==sub_000000014005FAB0("eftMouseButtonDown",0xaf64014c86022b6bull)||event.subtype==sub_000000014005FAB0("ightMouseButtonDown",0xaf640f4c86024335ull)){if(ui->mouse->captured==p)ui->inputHandled=true;}}






```
Original-image compatibility: guarded runner, originaldump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, recovered pages excluded. Fixed flags, compiled only.
