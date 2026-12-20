struct D2UnitStrc;
struct Unit;
struct Unit_140076480;
struct Room_140076480;
bool sub_0000000140284900(D2UnitStrc*); // 0x140284900
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
D2UnitStrc*sub_0000000140132810(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132810
bool ResolveProjectileAim(D2UnitStrc*,D2UnitStrc*,int,int,int*,int*); // 0x1402DC430
// Inferred ordinary modernAPI role established ONLYfrom complete known RequestAtTarget caller: pathType17+resolvedtarget, actualmissileID/level andtwo coordinateoutputs gate the localmissilerequest. Allsix inputs unchanged; no callee-body inspection/reconstruction or unprovedclobber/purityclaim. Name is not an originalidentity claim.
// Full primaryUI/automap3919 old4C5420, exactmatchedparent1B9060 confirmsfiveactualinputs. Currentpredictiveaim branch is a labelled localversionextension; knownordinaryCUNITtarget result has canonicalRoom-labelledreturn but callerusesactualUnitview asindependentlyverified1B7730. APIs remainopaque.
// 0x1401B7840
D2UnitStrc*sub_00000001401B7840(D2UnitStrc*u,int missile,int skill,int level,int castId)
// iblis: differs full primaryAUTOMAP_RequestAtTarget returns spawnedmissile ornull, exactly currentRAXreturn. Priorvoidcaller view merelyignored this actualresult; allfiveinputslots retained.
{int x,y;D2UnitStrc*target;if(!sub_0000000140284900(u)||!(target=reinterpret_cast<D2UnitStrc*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u))))||!ResolveProjectileAim(u,target,missile,level,&x,&y)){if(!sub_00000001401B7730(reinterpret_cast<Unit*>(u),&x,&y))return nullptr;}if(!x||!y)return nullptr;return sub_0000000140132810(u,missile,x,y,skill,level,castId,0,0);}
