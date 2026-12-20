struct D2UnitStrc{int type;char a4[0x10C];unsigned hitClass;};
void sub_00000001400E2380(void*,int,int,int,int,int,int); // 0x00000001400E2380
// Full ordinary modern7ABI independently audited and officialmatched1FFA40: classicused8thspeed-jitter removed. Body remainsopaque, all7inputsretained.
// Complete primary Client/UNIT/UnitMode.cpp648 UNITMODE_SetModeOverlay; exact1CDAE0 inlinedSetUnitMode source antecedent supplies sameunit/mode role. ModernhitkindsC0/D0 addoverlay136/138 withsameactualAPI.
// 0x00000001400CD890
void sub_00000001400CD890(D2UnitStrc*u,int mode){if(!u)return;if(u->type==0){if(mode!=0&&mode!=4&&mode!=19)return;}else if(u->type==1){if(mode!=0&&mode!=3&&mode!=13)return;}else return;const unsigned flags=u->hitClass;const unsigned kind=flags&0xF0;const bool hasLow=(flags&15)!=0;const bool hasKind=kind!=0;if(!static_cast<unsigned char>(hasLow&hasKind))return;if(kind==0x20)sub_00000001400E2380(u,0x51,2,0,0,0,0);else if(kind==0x30)sub_00000001400E2380(u,0x24,2,0,0,0,0);else if(kind==0x40)sub_00000001400E2380(u,1,2,0,0,0,0);else if(kind==0x10)sub_00000001400E2380(u,0x36,2,0,0,0,0);else if(kind==0x70)sub_00000001400E2380(u,0x93,2,0,0,0,0);else if(kind==0x80)sub_00000001400E2380(u,0x15,2,0,0,0,0);else if(kind==0x90)sub_00000001400E2380(u,0x71,2,0,0,0,0);else if(kind==0xC0)sub_00000001400E2380(u,0x136,2,0,0,0,0);else if(kind==0xD0)sub_00000001400E2380(u,0x138,2,0,0,0,0);}

// Non-original explicit byte-width bool-value conjunction on the same already-cached flag word; no extra reads or side effects compared with primary logical conjunction.
