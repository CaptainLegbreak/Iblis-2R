
## 2r-lanes0709-esk (esk), 2026-12-17 09:02:18

Five scratch compiles,4 source hypothesis changes (fourth was accidentalduplicate: textreplace missed newerout-result wrapper, correctedfifth checkedassert). All182/native191. Nativefirstid resultEBX, versionESI/listRDI/gameRBP; secondtype resultEDX immediatelyused, sourcefirstidEDI/typeEBX+sharedzero/versionR14/listRSI givesextraNVsave anddifferentconditionalrestore scope. Native validity range LEA[id-1]/CMP-3; source canonicalizes equivalent!=0/!=-1 toLEA[id+1]/CMP1. Unsignedid representation, non-original out-result helper forbothGet calls, andexplicitunsigned[1,FFFFFFFE] rangeallinert. No inventedcalleeclobbers; real250EA0 and3772D0 callsretained. Current out-wrapper accuratelylabelled non-original semanticview, noexactclaim.
