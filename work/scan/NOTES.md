Top lever line (Round 14): levers that actually moved a byte today: (1) early-return/ternary bool flow on 141071DC0 (first diff +0x46 -> +0x86, 216 -> 217 B) and (2) reversing Sum0/Sum1 call order on 1410026E0 (frame 0xa0 -> 0x90, first diff +0x11 -> +0x1f); levers that never moved a byte: removing vAt/vNoise 16-byte temps, const-reference vOffset, split/named locals, int/!!bool type changes, and verbose bool/Sum0-first ordering only moved bytes backward or changed only size/instruction count.
# Round 7 scan notes

## Count gap: 7,032 open in the string scan vs about 10,900 open with no anchor

The 7,032 (now 7,018 at origin 243de28f39) is the right count for the string scan's open-target pool: from 57,333 functions in build/functions.json it removes middleware/protected/missing states, functions under 16 bytes, every function held in queue matched/attempted/submitted/claimed/untried/equivalent (44,908 VAs, with overlap), and the VAs in matched_neighbours_skip.txt, string_anchors_skip.txt, tools/skip_list.txt and the wide4 DO_NOT_TOUCH set; of the 7,018 left, 1,438 carry rare strings, 545 are skipped as known modules and 5,035 are skipped for having no rare string. The roughly 10,900 figure is the older wide4 scan's 10,999 open candidates from origin 2b549872, which used a different pool: size 16-2,000 only, states missing/protected/stub removed, not matched and not in attempted/submitted/claimed/untried, with the 1409/14086 blocks and do-not-touch notes excluded, and with no rare-string filter; it is not comparable to the current 7,018 and is not the count of all open functions. The string scan's skips do hide candidates from the string-anchor list (5,035 open functions with no rare string plus 545 known-module functions), but they do not hide them from the duplicate-body scan: dup_bodies.py reads every function in build/functions.json, classifies open as state not middleware/protected/missing and not in any queue, and finds 30 open functions in open-only duplicate groups (0 mixed), so the rare-string and known-module filters are not hiding duplicate candidates.

Round 12 lever table: early-return/ternary bool flow moved 141071DC0 first diff +0x46 -> +0x86 and size 216 -> 217 B (0 B gap, target still has mov r10b,1 vs cand jne); reversing Sum0/Sum1 call order shrank 1410026E0 frame 0xa0 -> 0x90 and moved first diff +0x11 -> +0x1f (size became 415 vs 441 B); Round 11 declaration order moved 1410C03D0 first diff +0x0 -> +0x14 (425 vs 426 B).

Round 13 lever table: verbose bool ok=true (141071DC0 A1) gives 216/217 B, 60/60 ins, first diff line19 +0x46 je 0x141071e84 vs je 0x141071e83, line36 mov r10b,1 vs mov dil,1; restoring Sum0-first order in 1410026E0 (A1-A8) gives frame 0xa0, first diff line6 +0x11 sub rsp 0x90 vs 0xa0 (440/441 B, 109/109 ins), while A9 stays frame 0x90 with line9 movups xmm6,[r8] vs movaps xmm6,[rip]; no source change kept both frame and pointer load.
adjacent porting works on functions of 200 bytes or less, and above that the source files are too unrelated to help.

# Round 23 vtable-neighbour scan

work/scan/vtable_nbr.py/.json/.md: 43187 function-addressing data qwords; 1286 runs of 3+ with a matched slot; 406 middleware runs skipped; 880 kept; 546 kept runs with an open slot; 1837 unique open functions covered. Top run 0x14164C9F8 (D2Game, 171 slots, 76 open, 59 open next to matched). Job 2 140EBF670 stride retest: same DIFF at +0x17, target `mov edx, edx` vs ours `mov r9d, edx`; line-8 behavior logged in work/140EBF670/NOTES.md. Job 3 Family 10 anchor 1405BEB60: 8 attempts, all DIFF (size 454/555/542/552/555/542/555/555 vs 549), blocker logged in work/1405BEB60/NOTES.md, members not adapted.

# Round 24 vtable-run targets

Run 1 0x14164C9F8 (D2Game server skill-handler table): 140445E10 SKILLS_SrvDo028 EQUAL 450/450 submitted; 1404456E0 SKILLS_SrvDo025_Enchant EQUAL 666/666 submitted; 1404482D0 SKILLS_SrvDo035 DIFF 456/469.
Run 3 0x141628858 (D2Client skill-handler table): 1401D2120 client skill handler DIFF 663/652; 1401CF8E0 client unit callback DIFF 601/606; 1401C3590 client missile-cast handler DIFF 595/590.

# Round 25 run 1 and run 2 targets

Run 1 0x14164C9F8: 1403B0DD0 SKILLS_SrvDo001_Attack_LeftHandSwing EQUAL 1277/1277 submitted; 1403B12D0 SKILLS_SrvDo002 DIFF 856/892; 140447790 SKILLS_SrvDo033_PsychicHammer DIFF 1275/1283; 14044DB60 SKILLS_SrvDo047_CloakOfShadows DIFF 1012/989; 14045E5B0 SKILLS_SrvDo056_Golem DIFF 1217/1207.
Run 2 0x1417AE5A0: 140F295A0, 140F28C20, 140F2A420 are SIMD float/coordinate routines, a different kind from the tiny interface-wrapper neighbours; stopped at attempt 1 each.

# Round 26 size-checked run 1 and PsychicHammer retry

Added size check under method line in vtable_nbr.md: nearest matched neighbour must be within 30% of target size. Run 1 passing open slots: 14045F370 SKILLS_SrvDo058_Revive DIFF 1088/1083, 273/273; 140453050 SKILLS_SrvDo158 DIFF 715/709, 188/191. Only 2 slots in run 1 passed the check. 140447790 SKILLS_SrvDo033_PsychicHammer retry: 2 attempts, best 1278/1283 bytes, 326/332 ins; seven missing instructions identified before edit (3 version-pointer leas, 2 skill-record spill/reload, nSkillLevel reload, MONSTERS_IsBoss movzx/and); attempt 1 change fixed the flag-test instruction. 1403B0DD0 release reason recorded in near_misses.md and not retried.

## Round 27

- Added vtable_nbr2 scan over the 546 runs with open slots: 1221 currently open slots, 50 qualified at <=30% nearest-matched size gap in 41 tables (43 unique functions).
- Selected top 5 unique target slots by gap: 1409EEBF0 (rank 1), 140F305A0 (rank 2; ranks 3 and 4 repeat it), 140453050 (rank 5), 140801830 (rank 6; ranks 7 and 8 repeat it), 140A23630 (rank 9).

## Round 27 results

- Ranked list top 5 unique targets worked in order:
  - 1409EEBF0 (rank 1): tt_face_load_strike_metrics, 866 B; EQUAL 866/866, 252/252; source audit matches entry registers, byte/mask setup and defaults; submitted (claim `0a28d0d549`, submit `cfeebd9a7e`).
  - 140F305A0 (rank 2): sub_0000000140F305A0, 426 B; best DIFF 426/426, 108/108 (5-byte XMM register diff).
  - 140453050 (rank 5): SKILLS_SrvDo158, 709 B; best DIFF 718/709, 189/191 (Round 26 best 715/709, 188/191 remains closer in bytes).
  - 140801830 (rank 6): Dispatcher_140801830::AddListener, 346 B; best DIFF 358/346, 110/100.
  - 140A23630 (rank 9): pm_dx12::Device::CreateBuffer, 644 B; best DIFF 648/644, 157/157.

## Standard start of every round

1. Run `work/scan/vtable_nbr2.py` with the venv Python. It scans all 546 tables with open slots, measures the size gap to the nearest matched slot in the same table, and ranks open slots with gap <= 30% (smallest first).
2. Work the next unworked distinct targets from `work/scan/vtable_nbr2.md` / `.json`, in rank order. Skip targets already claimed by another chat.
3. Before each build, read the matched slots in the same table for the name and arguments, and read the nearest matched neighbour source for style.
4. Use at most five attempts per target. A scratch call with `run_match.py --scratch` must record nothing.
5. Before every submit, audit the source for the same entry registers, byte/mask setup, and default values as the original. Claim and submit as soon as EQUAL and the audit pass.

## Round 28 results

- Fixed `C:/Users/Capta/AppData/Local/Temp/run_match.py`: it now forwards `--scratch` and `--src`; a scratch call suppresses `record_try` so it records nothing. Test on 140F305A0 kept tries at 213 before and after a scratch call.
- Ranking: rank 10 141370CC0 was skipped because another chat held `queue/claimed/141370CC0.json`. Worked ranks 11-15.
- Targets:
  - rank 11 1409F6750: FreeType `cf2_decoder_parse_charstrings`, 881 B; best DIFF 881/881, 216/216 (6-byte store order at +0x146).
  - rank 12 1409BD8C0: `Settings_1409BD8C0::Load`, 1074 B; best DIFF 1040/1074, 285/296.
  - rank 13 1409E3180: FreeType `cff_size_request`, 499 B; EQUAL 499/499, 134/134; source audit passed; submitted.
  - rank 14 1401F6960: `sub_00000001401F6960`, 341 B; best DIFF 338/341, 81/83.
  - rank 15 140B3D330: `Cache_140B3D330::SetData`, 250 B; best DIFF 252/250, 67/67 (pData/nBytes register swap).
- Job 3 retry 140F305A0 (rank 2): copied neighbour `FiniteAbs2(tInf, x)` operand pairing, giving xmm1/xmm0/xmm2 as target; EQUAL 426/426, 108/108 on the single real attempt; source audit passed; submitted.

**First near-miss fix:** when the size and the instruction count are both equal and only an operand differs, look for the matched neighbour that shows the same pairing and copy that pairing.

## Round 29 results

- `140F305A0` matched by the verifier (Round 28 submit).
- Near-miss retries: `1409F6750` (rank 11) best DIFF 881/881, 216/216 (6-byte store order at +0x146, one retry); `140B3D330` (rank 15) best DIFF 252/250, 67/67 (pData/nBytes register swap, one retry).
- Rank 16 `140A5D8A0`: `pm_dx12::CmdQueue::Present`, 456 B; best DIFF 469/456, 114/114.
- Rank 17 `140223C80`: `sub_0000000140223C80`, 226 B; best DIFF 227/226, 60/59.
- Rank 18 `1409E6B90`: FreeType `sfnt_init_face`, 2292 B; EQUAL 2292/2292, 626/626; audit passed; submitted and matched by verifier.
- Rank 19 `1408B6500`: `Owner_1408B6500::SwapAt`, 471 B; best DIFF 471/471, 95/95.
- Rank 20 `14136FD50`: `sub_000000014136FD50`, 615 B; real attempt DIFF 612/615, 149/152 (recorded at start of Round 30).

## Round 30 results

- Job 1 leftovers closed: `14136FD50` real attempt DIFF 612/615, 149/152; Round 29 results written; `1409E6B90` matched by verifier; consistency rebuilt and pushed.
- Job 2 targets worked in order: rank 21 `14150DBB0`, rank 22 `1401BD6F0`, rank 24 `14012D0F0`. Rank 23 `140FBCB90` was skipped because it is already matched.
  - rank 21 `14150DBB0`: `Wrapper_14150DBB0::GetInstallationId`, 429 B; best DIFF 420/429, 103/115.
  - rank 22 `1401BD6F0`: `sub_00000001401BD6F0`, 409 B; EQUAL 409/409, 112/112 (1 LTCG dropped-argument setup); audit passed; submitted.
  - rank 24 `14012D0F0`: `sub_000000014012D0F0`, 1129 B; best DIFF 1128/1129, 317/323.
- Job 3 near misses `1409F6750` and `140B3D330` left closed; no tiny fix found in Round 29 retries.

## Round 31 results

- Supply check: 43 distinct functions in vtable_nbr2; 19 worked, 6 matched by others, 2 attempted by others, and **16 open and unworked** at ranks 25, 26, 29, 30, 31, 32, 33, 35, 39, 40, 42, 43, 45, 46, 48, 50. Fewer than 10 did not apply, so no fresh ranking was needed.
- Worked next three unworked ranks:
  - rank 25 `14080E7D0`: `sub_000000014080E7D0`, 289 B; best DIFF 291/289, 83/82.
  - rank 26 `140D0FD30`: `sub_0000000140D0FD30`, 637 B; best DIFF 630/637, 147/154.
  - rank 29 `140CE3700`: `sub_0000000140CE3700`, 705 B; best DIFF 692/705, 169/172.
- Verifier check: `1401BD6F0` now matched by the verifier (fifth confirmed close from the ranking scan).

## Round 32 results

- Worked vtable_nbr2 ranks 30-32:
  - rank 30 `1403B72B0`: `sub_00000001403B72B0`, 950 B; best DIFF 952/950, 241/244 (2 LTCG dropped-argument removals). Not within the operand-pairing condition because instruction counts are not equal.
  - rank 31 `140B3BCF0`: `sub_0000000140B3BCF0`, 379 B; best DIFF 362/379, 99/100.
  - rank 32 `1401BD3E0`: `sub_00000001401BD3E0`, 606 B; EQUAL 606/606, 158/158 (2 LTCG); audit passed; submitted.
- Built vtable_nbr3: gap limit 40%, accepts the second-nearest matched slot when it is the close one, drops matched/occupied/worked. Result: 65 new distinct functions in 56 tables (76 slots; 23 via second-nearest).

## Round 34: move to build 91923

- Switched local branch back to `main` at origin build 91923 and read `docs/BUILD91923.md` and commit `e4ebe72bf5`. Old branch `round33b-95032` and its commits were left untouched.
- New build config image: `d2r91923.exe` (sha256 820f0ef2...), unprotected Release D2R.exe, image base 0x140000000. The image file does not exist on this computer: absent at `C:/D2-Matching/ROTW-95032/image/d2r91923.exe`, `C:/D2-Matching/ROTW-95032/d2r91923.exe`, and `~/d2r91923.exe`. `~/.iblis-2r.json` still points at `d2r95032-filled.pe`, so `common.settings()` exits with the build 91923 error; it was not edited.
- New tree: `build/functions.json` has 56,727 functions (44,189 unattributed, 6,874 named_unfiled, 5,663 middleware, 1 stub). Open targets after excluding middleware and queue matched/submitted/equivalent/claimed: **12,076** (11,190 unattributed, 885 named_unfiled, 1 stub).
- Old vtable_nbr3 target list (65 distinct functions): old VAs and old `sub_...` names are absent from the new tree; 62 of 65 map by address through `build/r95032.json` / `build/r91923.json` pairs to new VAs (58 unattributed, 4 named_unfiled); 3 do not map (`14136FFC0`, `140CD5530`, `140404B70`). No old target maps by name.
- Step 3 vtable scan did not run: the scan needs the new image, and `d2r91923.exe` is missing. No scan ranking and no Round 34 target work. Need the owner to provide `d2r91923.exe` and run `tools/setup.py --image PATH` without editing `~/.iblis-2r.json` by hand.
