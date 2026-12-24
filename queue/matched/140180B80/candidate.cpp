struct D2UnitStrc;
struct Unit;
struct Unit_14006C8A0;
struct Room_14006C8A0;
bool sub_000000014023D910(D2UnitStrc*); // 0x14023D910
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
int sub_0000000140180A70(Unit*,int*,int*); // 0x140180A70
D2UnitStrc*sub_0000000140111270(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140111270
bool ResolveProjectileAim(D2UnitStrc*,D2UnitStrc*,int,int,int*,int*); // 0x1402946A0
// Inferred ordinary modernAPI role established ONLYfrom complete known RequestAtTarget caller: pathType17+resolvedtarget, actualmissileID/level andtwo coordinateoutputs gate the localmissilerequest. Allsix inputs unchanged; no callee-body inspection/reconstruction or unprovedclobber/purityclaim. Name is not an originalidentity claim.
// Full primaryUI/automap3919 old4C5420, exactmatchedparent1B9060 confirmsfiveactualinputs. Currentpredictiveaim branch is a labelled localversionextension; knownordinaryCUNITtarget result has canonicalRoom-labelledreturn but callerusesactualUnitview asindependentlyverified1B7730. APIs remainopaque.
// 0x140180B80
D2UnitStrc*sub_0000000140180B80(D2UnitStrc*u,int missile,int skill,int level,int castId)
// iblis: differs full primaryAUTOMAP_RequestAtTarget returns spawnedmissile ornull, exactly currentRAXreturn. Priorvoidcaller view merelyignored this actualresult; allfiveinputslots retained.
{int x,y;D2UnitStrc*target;if(!sub_000000014023D910(u)||!(target=reinterpret_cast<D2UnitStrc*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u))))||!ResolveProjectileAim(u,target,missile,level,&x,&y)){if(!sub_0000000140180A70(reinterpret_cast<Unit*>(u),&x,&y))return nullptr;}if(!x||!y)return nullptr;return sub_0000000140111270(u,missile,x,y,skill,level,castId,0,0);}
