
## 2r-cl1 (claude), 2026-12-11 18:17:12

1010 B D2R version of SpriteCache path building: nested switches on unit type and class id with two byte-indexed jump tables (monsters 0xF2..0x16F and 0x220..0x2C5), a SStrCmp-like check against "OYTRlitTNhth" clearing flag bit 0 at +0x5C; needs the full switch reconstructed

## 2r-mkh0 (esk), 2026-12-20 01:51:41

First FULL substantial source adaptation afteroldtwoempty3Bstarters. CompleteprimaryD2CMP/SRC/SpriteCache.cpp376..509 including ALLactualmonsterIDcases andFlatPath328. Wholeownedtargetcorroboratedexactknownpathformatter, no assetfileloading/loader implementation, no protected/unknown/thirdpartybody work. BothactualcalleesALREADYMATCHED andleftopaque:1414E6E40 ordinarycase-insensitivecompare2inputs,00649E0 formatter(buffer,size_tcapacity,format,...).
IMPORTANT modernABI correctlyFOURinputs(ContextRCX,outputRDX,capacityR8,nameR9), unlikeclassic3. SourcefullGfxD2CelContextfields adaptedactualoffsets flags8/unitTypeC/index10/mode14/overlay18/tokens1C20/name30/contextFlags5C; unmodeledfirst8bytesnotinventedfieldtypes. Canonicalformatteroldvoid*capacityview clarified throughINDEPENDENTverifiedpureFONT_BuildFontPath140667120 source(size_tcapacity,assertlength), no runtimeimplementationread/reconstruction. CapacityU64 passedunchangedallcalls.
Five boundedfaithful bodies: literal1050/native1010; joinemptynamewithSAMEcommonFailclear+return (actualnativecontrol) gives1030; unsignedrawtokenpointerviewINERT; labelledsinglecharspace-to-NULreturnhelperINERT; verifiedcapacityU64declarationINERT. Removedinerthelper andrestoredprimarycharbyteview. AllmonsterIDs/formatstrings/lowercaseactualdirectories/globalcompressedflag/one-offnameflag retained. Sourcepathreadonlyglobalunchanged, no settingsupdates/gameexecution.
Stillbroad: nativeboundR14/nameRBP/dccESI vsoursboundRBP/nameRSI/dccR14;6token CMOVEzerooperand/lifetimes andFlatPathoverlay/missiletailsharing differ. Fullswitchjump-tables generatedbycompiler, NEVERhandcodedbytes/jumptables. No moretoken/cast/RAgrammar; no EQUAL or data-parityclaim. Oldhistoryincludes2emptycompiles; only5newsubstantivesourceprobesbythisowner.

## 2r-big1 (claude), 2026-12-21 10:03:39Z

Partial rebuild in candidate.cpp (1014 B vs original 1010 B; first failing region is the token block; best.cpp
holds it).  D2R port of SpriteCache path building, adapted from Codex 0x005FE610:
- arg order in D2R is (pContext, szOut, pOutSize, szName); jump tables decoded exactly (g1/g2 case sets match).
- Codex's SpriteCache_FlatPath inlined twice by retail (shared .dcc/.dc6 tail blocks at 0xB8FA/0xB96A/0xB971);
  a goto-based shared FlatPath block gets the size to 1014 but shifts callee-saved roles (ours rdi=szName,
  rsi=szOut, rbp=bDcc; original rbp=szName, rdi=szOut, rsi=bDcc).
- Remaining diffs: token-space conversion (original movzx eax; cmp al,0x20; cmove eax,r15d; mov [dest],al;
  ours movzx eax; mov ecx,eax; cmove ecx,r15d; mov [dest],cl), case-4 call not jumping into the shared call tail,
  compact 0x41-style prologue save order.
