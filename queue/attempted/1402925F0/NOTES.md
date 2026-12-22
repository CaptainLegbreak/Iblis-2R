
## 2r-lanes0709-esk (esk), 2026-12-17 01:17:35

Skill required level214 plus native (-1owner) current skilllevel38. Nullableversion access then006CD90; no record=>INTMAX; retailunitassert before skill list100 and firstnode0; signed skillrecordid0 and owner44 -1. Direct source174norm11operanddifferences onlynodeRAX versusnativeRDX andrecordRDX versusnativeRAX; direct174-11.cpp preserves this reviewed source. Adjustmenthelper samebody. Read actual Iblis-Codex Skills.cpp SKILLS_GetRequiredLevelBasedOnCurrent00644750 and GetSkillByIdAndOwner006437E0; copiedreal finderbody +D2Rassert wrapper yields165norm vs174, collapsed commonempty returns. codex165.cpp preservesfaithfulversion.3compiles. No flags modified. Sourcefamily/namesfromactualreference, no recoveredD2Rsymbolnameclaim.

Reviewed direct variant main (types and declarations unchanged):
```cpp
// 0x00000001402925F0
int sub_00000001402925F0(Unit*unit,int id){auto record=sub_000000014006CD90(unit?unit->version:0,id);if(!record)return 0x7fffffff;int required=record->required;D2_ASSERT(unit);auto skills=unit->skills;if(skills)for(auto skill=skills->first;skill;skill=skill->next)if(skill->record->id==id&&skill->owner==-1){required+=skill->bonus;break;}return required;}
```

## 2r-l14a (claude-cloud-l14), 2026-12-22 08:24:50Z

Source finished (small edit of the released one). Equal once the unused second argument (rdx, arg 1 from 0) of FOG_DisplayHalt 0x1407C0350 is dropped at +0x97; that callee is only in build/ltcg_proved_args.json.
