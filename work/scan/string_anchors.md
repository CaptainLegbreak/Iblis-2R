# String-anchor supply scan

Generated: 2026-12-23T15:43:01Z  
Origin/main: `9a495a1883cad3c0efac5b92e7d91b56678a3a54`  
Rule: open targets = state not middleware/protected/missing, size >= 16, not in origin queue matched/attempted/submitted/claimed/untried/equivalent, not in work/scan/matched_neighbours_skip.txt, work/scan/string_anchors_skip.txt, tools/skip_list.txt or wide4 DO_NOT_TOUCH. Rare string = referenced printable string appearing in <= 3 open targets and <= 3 matched functions (queue/matched, state not middleware/protected/missing, size >= 16). Matched candidates exclude known modules. Rank: rare-string count descending, then open body size ascending.

- open functions analysed: 7018
- matched functions analysed: 35944
- rare strings: 6593
- open targets carrying rare strings: **1438**
- open targets with at least one matched function sharing a rare string: **410**
- open targets skipped as known modules: 545
- open targets skipped with no rare string: 5035

## Top 20 open targets

| Rank | Open VA | Size | Rare strings | Matched sharing | Matched count | Rare strings (open/matched counts) |
|---:|---|---:|---:|---:|---:|---|
| 1 | 0x0000000140699510 | 34930 | 576 | 82 | 82 | AcceptChanges [1/0]; AcceptCharacterOptions [1/0]; AcceptGameInvite [1/0]; AcceptWindowModeChange [1/0]; ActivateTab [1/0]; AddOrRemoveFriend [1/0]; AutocompleteInputTextboxMessage [1/0]; BankPanelMessage [1/0]; ... (+568) |
| 2 | 0x0000000140862680 | 34878 | 148 | 4 | 4 | ChangeVisibilityOnDataEventComponent [1/0]; ColorTransform [1/0]; DecalDefinitionComponent [1/0]; DecalPlatformTierComponent [1/0]; DirectionalLightDefinitionComponent [1/0]; EntityAttachmentDefinitionComponent [1/0]; FadeTargetComponent [1/0]; IKComponent [1/0]; ... (+140) |
| 3 | 0x0000000140D0B2A0 | 2480 | 68 | 0 | 0 | CfgAutoMap [1/0]; CfgAutoMapCenter [1/0]; CfgAutoMapFade [1/0]; CfgAutoMapNames [1/0]; CfgAutoMapParty [1/0]; CfgBelt1 [1/0]; CfgBelt2 [1/0]; CfgBelt3 [1/0]; ... (+60) |
| 4 | 0x00000001414F4560 | 6732 | 67 | 0 | 0 | A memory allocation request failed. This is serious badness and things are severely screwed up if this ever occurs. [1/0]; A requested feature, protocol or option was not found built-in in this libcurl due to a build-time decision. [1/0]; CURLE_ [1/0]; CURLE_COULDNT_CONNECT [1/0]; CURLE_COULDNT_RESOLVE_HOST [1/0]; CURLE_COULDNT_RESOLVE_PROXY [1/0]; CURLE_FILESIZE_EXCEEDED [1/0]; CURLE_GOT_NOTHING [1/0]; ... (+59) |
| 5 | 0x0000000140621880 | 19254 | 67 | 4 | 4 | PhysicsApplyForceOnDynamicComponent [1/0]; PhysicsApplyForceOnDynamicDefinitionComponent [1/0]; PhysicsBoxDefinition [1/0]; PhysicsCapsuleDefinition [1/0]; PhysicsClothComponent [1/0]; PhysicsClothDefinitionComponent [1/0]; PhysicsClothStandbyComponent [1/0]; PhysicsComponent [1/0]; ... (+59) |
| 6 | 0x00000001408E1670 | 12344 | 59 | 3 | 3 | ClutterDensity [1/0]; ClutterDesc [1/0]; Density [1/0]; FogDensity [1/0]; FootstepMaterial [1/0]; FootstepMaterialVFX [1/0]; GrassAlphaThreshold [1/0]; GrassAtlas [1/0]; ... (+51) |
| 7 | 0x00000001406DCB60 | 23770 | 59 | 8 | 8 | AudioEmitterComponent [1/0]; AudioEmitterWindComponent [1/0]; AudioEnvironmentOverrideComponent [1/0]; DefaultAttachmentTransformComponent [1/0]; DefinitionPreloadComponent [1/0]; MountableObjectComponent [1/0]; ObjectMountPointComponent [1/0]; OverrideAttachmentTransformComponent [1/0]; ... (+51) |
| 8 | 0x0000000140F3E090 | 16295 | 58 | 22 | 22 | CAnnotation [1/0]; CLayerCompileCache [1/0]; CLayerGraphCompileCache [1/0]; CLayerGraphCompileCache_LayerSlot [1/0]; CParticleAttributeDeclaration [1/0]; CParticleEffect [1/0]; CParticleNodeSamplerData_Shape [1/0]; CParticleNodeSamplerData_Texture [1/0]; ... (+50) |
| 9 | 0x000000014054D670 | 14981 | 51 | 0 | 0 | AimLayersComponent [1/0]; ChangeMeshLayersOnAttachComponent [1/0]; DeadAnimationSpeedOverrideComponent [1/0]; EnableEquipmentAnimationLayerComponent [1/0]; EquipmentAnimationLayersComponent [1/0]; FidgetAnimationComponent [1/0]; LookAtAnimationControlComponent [1/0]; MissileReleasePointComponent [1/0]; ... (+43) |
| 10 | 0x0000000140848050 | 3686 | 48 | 0 | 0 | ALPHA_BLEND [1/0]; ALPHA_REMAP [1/0]; ALPHA_THRESHOLD [1/0]; APPLY_DEPTH [1/0]; APPLY_SELECT [1/0]; APPLY_VOLUMETRIC [1/0]; BLEND_MODE [1/0]; BLOOD_MAP_BLEND [1/0]; ... (+40) |
| 11 | 0x00000001407BD250 | 6852 | 47 | 2 | 2 | %lld [1/0]; 1 - 2 hours [1/0]; 1 - 4 hours [1/0]; <%s>%s [1/0]; Application [1/0]; BlizzardError.Assignments [1/0]; BlizzardError.BuildNumber [1/0]; BlizzardError.IssueType [1/0]; ... (+39) |
| 12 | 0x000000014007C870 | 1706 | 41 | 0 | 0 | Character.AnimationEvent [1/0]; Character.Class [1/0]; Character.MissileMode [1/0]; Character.PlayerMode [1/0]; Character.Skill.LeftHand [1/0]; Character.Skill.RightHand [1/0]; EVENTTYPE_ATTACK [1/0]; EVENTTYPE_DOSKILL [1/0]; ... (+33) |
| 13 | 0x0000000140052B00 | 1160 | 39 | 0 | 0 | because an invalid friend role was specified. [1/0]; because specified target is invalid. [1/0]; because that person has as many friends as possible. [1/0]; because the friends service was not initialized. [1/0]; because the given invitation is invalid. [1/0]; because the invitation already exists. [1/0]; because the target has received too many invitations. [1/0]; because you are already friends. [1/0]; ... (+31) |
| 14 | 0x00000001402CC9C0 | 1982 | 37 | 0 | 0 | Day Ambience [1/0]; Day Event [1/0]; Event Delay [1/0]; HD Day Ambience [1/0]; HD Day Event [1/0]; HD Event Delay [1/0]; HD Material 1 [1/0]; HD Material 2 [1/0]; ... (+29) |
| 15 | 0x0000000140EF3FF0 | 3566 | 37 | 0 | 0 | Atlas [1/0]; Atlas.Definition [1/0]; Atlas.Source [1/0]; Atlas.SubDiv [1/0]; Atlas.TextureID [1/0]; CustomTextureU.TextureU [1/0]; Doppler [1/0]; Doppler.DopplerFactor [1/0]; ... (+29) |
| 16 | 0x000000014133B7B0 | 9598 | 32 | 1 | 1 | Comma separated tags [1/0]; Fenway [1/0]; PUBLIC [1/0]; Stats.Telemetry.MessagesDropped [1/0]; Stats.Telemetry.MessagesEnqueued [1/0]; Stats.Telemetry.MessagesFailed [1/0]; Stats.Telemetry.MessagesPending [1/0]; Stats.Telemetry.MessagesRetrying [1/0]; ... (+24) |
| 17 | 0x0000000140765E60 | 1405 | 31 | 3 | 3 | aabbMargin [1/0]; boneIndex [1/0]; characterPush [1/0]; clientDebugDraw [1/0]; contactCount [1/0]; contactListKey [1/0]; dmFixture [1/0]; gameFlags [1/0]; ... (+23) |
| 18 | 0x0000000140D146E0 | 2580 | 31 | 8 | 8 | Music [1/0]; NPCSpeech [1/0]; OptionsMenuNPCSpeechTextOnly [1/0]; Row LanguageOptions [1/0]; Sound [1/0]; TTSSpeed [1/0]; TTSVolume [1/0]; TextOnly [1/0]; ... (+23) |
| 19 | 0x0000000140824450 | 12574 | 30 | 3 | 3 | BoundsComponent [1/0]; ModelDefinitionComponent [1/0]; ModelPlatformTierComponent [1/0]; ModelTerrainHeightBlendMode [1/0]; ModelVariationDefinitionComponent [1/0]; OverrideModelDefinitionComponent [1/0]; PhysicsBodyDefinitionComponent [1/0]; PrefabPlacementDefinitionComponent [1/0]; ... (+22) |
| 20 | 0x0000000140B4E320 | 3844 | 29 | 1 | 1 | -espec [1/0]; -size [1/0]; Invalid build config. Key layout has malformed identifier, expected 'key-layout-<number>'. [1/0]; Invalid build config. Missing or invalid Alignment value for static layout key '%s'. [1/0]; Invalid build config. Missing or invalid Archive Bits value for static layout key '%s'. [1/0]; Invalid build config. Missing or invalid Chunk Bits value for static layout key '%s'. [1/0]; Invalid build config. Missing or invalid E-Spec value for manifest key '%s'. [1/0]; Invalid build config. Missing or invalid Offset Bits value for static layout key '%s'. [1/0]; ... (+21) |

## Top 20 match details

### 1. 0x0000000140699510 (34930 B, 576 rare strings)

- 0x0000000140CC8800 (680 B): `AddProfile`; `ImportProfile`; `NewRule`
- 0x00000001404E0450 (1702 B): `PLAYER_CLASS`; `PlayerComponentVariant`; `bcVec3`
- 0x00000001406B31E0 (343 B): `D2WinFontFace`; `D2_LOCALE`
- 0x00000001406BA0F0 (343 B): `TableCellAlignment::Horizontal`; `TableCellAlignment::Vertical`
- 0x00000001406B3030 (428 B): `D2WinFontFace`; `D2_LOCALE`
- 0x0000000140666BF0 (541 B): `FloatPoint`; `ScaledIntRect`
- 0x00000001401C90B0 (1108 B): `SKILL_BUTTON`; `SkillSelectButtonSide`
- 0x00000001413EBB60 (1204 B): `ConvertCharacter`; `DeleteCharacter`
- 0x0000000140681A50 (1406 B): `OsVirtualKeyboard::Type`; `backgroundColor`
- 0x0000000140668440 (2655 B): `ESOUND`; `TabBarSizing`
- 0x0000000140F88E00 (10593 B): `Left`; `Right`
- 0x00000001406A24E0 (55 B): `LootFilterRuleType`
- 0x00000001406A27E0 (55 B): `ControllerInputIcon`
- 0x00000001406A2DE0 (55 B): `PlayerComponentVariant`
- 0x00000001406A30E0 (55 B): `DurabilityUrgency`
- 0x00000001406A33E0 (55 B): `SkillSelectCategory`
- 0x00000001406A36E0 (55 B): `SkillSelectButtonSide`
- 0x00000001406A39E0 (55 B): `FriendsListDataSource`
- 0x00000001406A3CE0 (55 B): `LevelUpType`
- 0x00000001406A3FE0 (55 B): `MiniMenuButtonMenu`
- ... 62 more matches in JSON

### 2. 0x0000000140862680 (34878 B, 148 rare strings)

- 0x0000000140621270 (203 B): `radius`
- 0x0000000140621580 (258 B): `radius`
- 0x00000001406CC910 (282 B): `down`
- 0x000000014065C030 (683 B): `down`

### 3. 0x0000000140D0B2A0 (2480 B, 68 rare strings)

No matched function shares a rare string.

### 4. 0x00000001414F4560 (6732 B, 67 rare strings)

No matched function shares a rare string.

### 5. 0x0000000140621880 (19254 B, 67 rare strings)

- 0x0000000140621270 (203 B): `radius`
- 0x000000014003D480 (242 B): `includeMask`
- 0x0000000140621580 (258 B): `radius`
- 0x000000014003DDC0 (548 B): `rollingResistance`

### 6. 0x00000001408E1670 (12344 B, 59 rare strings)

- 0x0000000140D04B10 (873 B): `high`; `medium`
- 0x00000001402619B0 (1185 B): `Normal`
- 0x0000000140F84A20 (3545 B): `Scale`

### 7. 0x00000001406DCB60 (23770 B, 59 rare strings)

- 0x00000001404E0450 (1702 B): `bcVec3`; `position`; `scale`
- 0x0000000140D37960 (548 B): `bcVec3`; `position`
- 0x00000001407097E0 (1006 B): `part`; `variant`
- 0x0000000140D38040 (1630 B): `bcVec3`; `position`
- 0x00000001404CDD40 (331 B): `scale`
- 0x00000001407C8C20 (425 B): `orientation`
- 0x00000001404D6920 (428 B): `bcVec2`
- 0x000000014021EF60 (827 B): `bcVec2`

### 8. 0x0000000140F3E090 (16295 B, 58 rare strings)

- 0x0000000140F674D0 (5927 B): `Auto`; `CParticleNode`
- 0x0000000140FB6110 (542 B): `CParticleRendererFeatureSet`
- 0x0000000140F6F260 (652 B): `CLayerCompileCacheAttrib`
- 0x0000000140F73470 (670 B): `CLayerCompileCacheRendererProperty`
- 0x0000000140F8C4D0 (782 B): `CProjectSettingsConstantItem`
- 0x0000000140F71980 (855 B): `CLayerCompileCacheSpatialLayer`
- 0x0000000140F5B0B0 (898 B): `CParticleAttributeList`
- 0x0000000140FB64C0 (1200 B): `CParticleRendererFeatureDesc`
- 0x0000000140FBBD50 (1454 B): `CParticleNodeSamplerData_EventStream`
- 0x0000000140F8B8A0 (2831 B): `CProjectSettingsLOD`
- 0x0000000140F9DAF0 (2915 B): `CParticleTimelineTrack`
- 0x0000000140F71F20 (3243 B): `CLayerCompileCacheSampler`
- 0x0000000140F6F720 (3336 B): `CLayerCompileCacheAttribSampler`
- 0x0000000140FB47E0 (3487 B): `CParticleNodeSamplerData_Text`
- 0x0000000140F84A20 (3545 B): `CParticleNodeSamplerData_AnimTrack`
- 0x0000000140F8D160 (3852 B): `CProjectSettingsAssets`
- 0x0000000140F7D860 (4372 B): `CParticleNodeSamplerData_DoubleCurve`
- 0x0000000140F59850 (5402 B): `CParticleAttributeSamplerDeclaration`
- 0x0000000140FB9E20 (5898 B): `CParticleNodeSamplerData_EventStream_Payload`
- 0x0000000140F7A1D0 (6913 B): `CParticleNodeSamplerData_Curve`
- ... 2 more matches in JSON

### 9. 0x000000014054D670 (14981 B, 51 rare strings)

No matched function shares a rare string.

### 10. 0x0000000140848050 (3686 B, 48 rare strings)

No matched function shares a rare string.

### 11. 0x00000001407BD250 (6852 B, 47 rare strings)

- 0x0000000140D4ED70 (333 B): `GameType`
- 0x0000000140F674D0 (5927 B): `Active`

### 12. 0x000000014007C870 (1706 B, 41 rare strings)

No matched function shares a rare string.

### 13. 0x0000000140052B00 (1160 B, 39 rare strings)

No matched function shares a rare string.

### 14. 0x00000001402CC9C0 (1982 B, 37 rare strings)

No matched function shares a rare string.

### 15. 0x0000000140EF3FF0 (3566 B, 37 rare strings)

No matched function shares a rare string.

### 16. 0x000000014133B7B0 (9598 B, 32 rare strings)

- 0x00000001413463A0 (252 B): `%s:%d`; `%u.%u.%u.%u:%u`

### 17. 0x0000000140765E60 (1405 B, 31 rare strings)

- 0x000000014003E690 (354 B): `aabb`; `userData`
- 0x000000014003DDC0 (548 B): `index`; `rollingResistance`
- 0x000000014003EC80 (242 B): `index`

### 18. 0x0000000140D146E0 (2580 B, 31 rare strings)

- 0x0000000140030480 (261 B): `AdvancedVO`
- 0x0000000140030590 (261 B): `AdvancedSFX`
- 0x00000001400306A0 (261 B): `AdvancedAmbient`
- 0x00000001400307B0 (261 B): `AdvancedCombat`
- 0x00000001400308C0 (293 B): `AdvancedUI`
- 0x00000001400309F0 (293 B): `AdvancedItems`
- 0x0000000140030C80 (312 B): `AdvancedPlayerSkills`
- 0x0000000140030B20 (351 B): `AdvancedMonsters`

### 19. 0x0000000140824450 (12574 B, 30 rare strings)

- 0x0000000140F674D0 (5927 B): `High`; `Medium`
- 0x0000000140F7A1D0 (6913 B): `High`; `Medium`
- 0x00000001404E00F0 (841 B): `Medium`

### 20. 0x0000000140B4E320 (3844 B, 29 rare strings)

- 0x0000000140B4F3E0 (186 B): `Invalid build config. Missing or invalid C-Key value for manfiest key '%s'.`; `Invalid build config. Missing or invalid E-Key value for manfiest key '%s'.`
