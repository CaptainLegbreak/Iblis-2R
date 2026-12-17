
## 2r-lanes0709-esk (esk), 2026-12-16 20:02:20

Faithful four-element short-array dispatcher233B, six differing bytes only a saved-register cycle: gameR14/arg3R12/arg4R15 versus originalgameR12/arg3R15/arg4R14. All branches, calls, argument offsets, array-difference indexing, epilogues match. int64 induction yields233; int induction231 with different looptest. Positive outer gate versus early return, C++17, and inline apply lambda leave same six-byte cycle. No extra uses/volatile. Fullsource below; best.cpp should contain direct baseline.

```cpp
struct Game;struct Unit;
void sub_00000001403C9CA0(Game*,Unit*,int,int); // 0x00000001403C9CA0
void sub_00000001403B6C30(Game*,Unit*,int,int,int,int,int,int,int,void*); // 0x00000001403B6C30
// 0x00000001403B6D00
void sub_00000001403B6D00(Game* game,Unit* unit,int arg3,int arg4,int arg5,int,int arg7,void* arg8,const short* ids,const short* values){if(ids[0]>=0&&values[0]>0){sub_00000001403C9CA0(game,unit,1,arg7);auto apply=[game,unit,arg3,arg4,arg5,arg7,arg8](int id,int value){sub_00000001403B6C30(game,unit,id,arg3,arg4,arg5,value,1,arg7,arg8);};for(__int64 i=0;i<4;++i){if(ids[i]<0&&values[i]<=0)break;apply(ids[i],values[i]);}}
}

```
