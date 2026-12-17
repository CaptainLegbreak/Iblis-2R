
## 2r-mkh0 (esk), 2026-12-16 18:25:47

Compatibility provenance: compared through the guarded runner against the documented original dump; the105 recovered code pages remain excluded.

Closest148B versus155B. Correct seven saved registers and both out-locals at rsp70/rsp78 come from capturing X/Y components separately through each getter's returned pointer. Original loads each pair as a qword and immediately copies/shifts the high32 into its own64-bit register before the next calls. Ordinary Point copies give139B: compiler keeps pairs packed and extracts high32 only after all margin calls, using fewer registers. Explicit packed-bit unions and unsigned64 high-coordinate temporaries give142B with delayed shifts; reading components independently gives148B with two DWORD loads per pair. Combining wide alias loads with independent Y reads reverts142B. Member method and C++17 do not improve148B.

All bounds semantics reproduced: lowerX, lowerY minus sum of the two margin getters, exclusive upperX/Y. Point input is8-byte value spilled to rdx home; Y read from high dword. Established Point/Widget getter declaration preserved, margin subtype casts reflect submitted1DAE80 signature. Kept clean individual-component source, no type punning or widened register probes.

## 2r-lanes0406-esk (esk), 2026-12-16 19:48:53

Original-image compatibility: guarded runner and original88ea dump, uncovered/recovered pages excluded.
New grounded retry: actual class Point with user-provided default constructor makes Windows x64 return-by-value use hidden RDX result buffer, matching getter calls with out-locals and RAX returned buffer pointer. Prior attempt declared explicit physical out-pointer free functions, which can affect caller SSA/aggregate capture. No Unit PATH getter applies to these widget methods.

New source family: user-provided Point default constructor plus actual return-by-value Widget methods models hidden RDX result-buffer ABI.154 B versus155, but reads output slots directly instead of target RAX-returned pointer, so this is a HYPOTHESIS, not a proved stronger source than earlier148 B direct out-pointer declarations. Incoming8-byte Point still passedbyvalue inRDX, so caller home slot matches. Existing PATH helper discovery does not apply to these Widget methods; do not repeat Unit accessors. Three getter/margin callees still open, exact source-level signature unknown; this blocks confidence about aggregate semantics. Earlier source preserved inherited-best.cpp locally and below.

Earlier direct-out-pointer candidate:
```cpp
struct Widget;
struct sub_00000001401F2EB0_Object;
struct Point { int x,y; };
Point* sub_0000000140667CC0(Widget*,Point*); // 0x0000000140667CC0
Point* sub_00000001401891A0(Widget*,Point*); // 0x00000001401891A0
int sub_00000001401DAE00(sub_00000001401F2EB0_Object*); // 0x00000001401DAE00
int sub_00000001401DAE80(sub_00000001401F2EB0_Object*); // 0x00000001401DAE80
// 0x00000001401DCAC0
bool sub_00000001401DCAC0(Widget* pWidget,Point point)
{
 Point positionOut,sizeOut;
 Point* pPosition=sub_0000000140667CC0(pWidget,&positionOut);
 int nX=pPosition->x;int nY=pPosition->y;
 Point* pSize=sub_00000001401891A0(pWidget,&sizeOut);
 int nWidth=pSize->x;int nHeight=pSize->y;
 int nMargin=sub_00000001401DAE00((sub_00000001401F2EB0_Object*)pWidget);
 nMargin+=sub_00000001401DAE80((sub_00000001401F2EB0_Object*)pWidget);
 if(point.x<nX || point.y<nY-nMargin || point.x>=nX+nWidth || point.y>=nY+nHeight)return false;
 return true;
}

```

## 2r-lanes0709-esk (esk), 2026-12-16 22:26:31

Read complete two prior attempts. New grounded probe copied actual independently verified 1891A0 GetSize with private class/noinline GetRect and recursive Scale bodies, preserving their real member linkage. This yields137B, not improvement: compiler forwards known output homes and reads DWORD fields directly, still not retail packed return-RAX loads and early high-half extraction. User-provided Point default constructor did not change137B. Earlier154B best retained automatically. New actual-callee availability does not by itself restore the opaque return-buffer alias contract. No casts/reference aliases added to force return-RAX. Three new own probes including inherited baseline.
