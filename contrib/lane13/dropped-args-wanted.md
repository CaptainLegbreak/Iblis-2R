# Unused arguments lane 13 would like in build/ltcg_dropped_args.json

Argument numbers count from 0. Every call site is listed below with the last write to the argument's register (made by
sites.py in this folder). Where it says WRITTEN, I read the code: the register is used for something else (a store or a
compare) and is not set up for the call.

Unblocked right away (source EQUAL once the entry is in): 0x14068CA60 arg 0 (0x14068A980), 0x1407C8EC0 arg 0 (0x14083D420),
0x140AA12E0 arg 0 (0x140AA1240), 0x1401AB040 arg 1 (0x1401EC8E0; same function shape as 0x140131460, whose arg 1 is in).

Useful later (the source still needs work, or the matcher change described at the end): 0x141299B40 arg 3 (0x14005A4C0),
0x140141120 arg 0 (0x140141910), 0x140748F60 arg 0 (0x1407497B0), 0x140140CC0 arg 0 (0x140141860), 0x1408540B0 arg 0
(0x14083E320), 0x140551CD0 arg 3 (0x14083E1B0), 0x14120FBD0 args 0 and 1 (0x14120E660, 0x1412103B0).

## Matcher cases (lane 15)
Three things stop a match after an argument setup is taken out:
1. 0x1413193D0: the first je stays in its long form although the target is in short range once the setup is gone
   (191 against 187 bytes; source in fix/1413193D0.cpp).
2. 0x140141910, 0x1407497B0, 0x140141860: our compiler hoists one lea rcx over a branch, so one setup serves two calls;
   the removal only takes setups right before a call (177 against 172 bytes; fix/140141910.cpp).
3. 0x14054F970, 0x14054ED90, 0x14054DE70, 0x14083E320: the loop after the removed setup is padded in ours and not in the
   original, because the padding depends on where the loop starts (fix/14054F970.cpp, fix/14083E320.cpp).

## 0x14068CA60 arg 0
- 0x1406E27F6 in 0x14066CF30: not set since the call at 0x1406E27DB
- 0x1406FA747 in 0x14068A980: not set since the call at 0x1406FA731
- 0x1406FD478 in 0x14068D760: not set since the call at 0x1406FD45D
- 0x1406FD499 in 0x14068D760: not set since the call at 0x1406FD478
- 0x14070A896 in 0x14069AB40: not set since the call at 0x14070A875
## 0x1407C8EC0 arg 0
- 0x140839022 in 0x1407C7CC0: WRITTEN by movzx ecx, byte ptr [rdi + 0xc4] at 0x140838FEC
- 0x1408AE8C3 in 0x14083D420: not set since the call at 0x1408AE8B3
## 0x140AA12E0 arg 0
- 0x140B19635 in 0x140A9F4A0: WRITTEN by mov rcx, r12 at 0x140B19618
- 0x140B1B15D in 0x140AA1240: not set since the call at 0x140B1B14C
## 0x1401AB040 arg 1
- 0x1401EC935 in 0x1401EC8E0: not set since the call at 0x1401EC91C
- 0x1401ED065 in 0x1401AAA60: not set since the call at 0x1401ED048
## 0x141299B40 arg 3
- 0x14005A633 in 0x14005A4C0: not set since the call at 0x14005A619
## 0x140141120 arg 0
- 0x14016F5D9 in 0x140140DA0: WRITTEN by mov rcx, qword ptr [r13] at 0x14016F5BA
- 0x14016F5FA in 0x140140DA0: not set since the call at 0x14016F5D9
- 0x14016F61A in 0x140140DA0: not set since the call at 0x14016F5FA
- 0x14016F645 in 0x140140DA0: WRITTEN by mov rcx, qword ptr [rdi] at 0x14016F628
- 0x14016F654 in 0x140140DA0: not set since the call at 0x14016F645
- 0x14016F680 in 0x140140DA0: WRITTEN by mov rcx, qword ptr [rdx] at 0x14016F671
- 0x14016F68F in 0x140140DA0: not set since the call at 0x14016F680
- 0x14016F7FF in 0x140140DA0: WRITTEN by mov rcx, rbp at 0x14016F7AD
- 0x14016F9E8 in 0x140141430: not set since the function start
- 0x14016FA43 in 0x140141430: not set since the call at 0x14016F9E8
- 0x14016FAC8 in 0x140141430: not set since the call at 0x14016FA43
- 0x14016FB13 in 0x140141430: not set since the call at 0x14016FAC8
- 0x14016FE6E in 0x140141910: not set since the function start
- 0x14016FE7D in 0x140141910: not set since the call at 0x14016FE6E
- 0x14016FE8C in 0x140141910: not set since the call at 0x14016FE7D
- 0x14016FEAB in 0x140141910: not set since the call at 0x14016FE8C
- 0x14016FECD in 0x140141910: not set since the call at 0x14016FEAB
## 0x140748F60 arg 0
- 0x1407B88A6 in 0x140748A60: not set since the call at 0x1407B888D
- 0x1407B88BD in 0x140748A60: not set since the call at 0x1407B88A6
- 0x1407B88DD in 0x140748A60: not set since the call at 0x1407B88BD
- 0x1407B8929 in 0x140748A60: not set since the call at 0x1407B891E
- 0x1407B8938 in 0x140748A60: not set since the call at 0x1407B8929
- 0x1407B8989 in 0x140748A60: not set since the call at 0x1407B897E
- 0x1407B8998 in 0x140748A60: not set since the call at 0x1407B8989
- 0x1407B8BAF in 0x140748A60: not set since the call at 0x1407B8B8B
- 0x1407B947E in 0x1407497B0: not set since the function start
- 0x1407B948D in 0x1407497B0: not set since the call at 0x1407B947E
- 0x1407B949C in 0x1407497B0: not set since the call at 0x1407B948D
- 0x1407B94BB in 0x1407497B0: not set since the call at 0x1407B949C
- 0x1407B94DD in 0x1407497B0: not set since the call at 0x1407B94BB
- 0x1407B9561 in 0x140749860: not set since the function start
- 0x1407B95E7 in 0x140749860: not set since the call at 0x1407B95BE
## 0x140140CC0 arg 0
- 0x14016FDBE in 0x140141860: not set since the function start
- 0x14016FDCD in 0x140141860: not set since the call at 0x14016FDBE
- 0x14016FDDC in 0x140141860: not set since the call at 0x14016FDCD
- 0x14016FDFB in 0x140141860: not set since the call at 0x14016FDDC
- 0x14016FE1D in 0x140141860: not set since the call at 0x14016FDFB
## 0x1408540B0 arg 0
- 0x1408AF7DB in 0x14083E320: not set since the call at 0x1408AF7C0
- 0x1408C32A7 in 0x140851C10: not set since the call at 0x1408C3291
- 0x1408C9052 in 0x140857A70: not set since the call at 0x1408C903C
- 0x1408C9076 in 0x140857A70: not set since the call at 0x1408C9052
- 0x14090A6C6 in 0x140898F80: WRITTEN by lea rcx, [r13 + 0x18] at 0x14090A695
## 0x140551CD0 arg 3
- 0x1405B64C2 in 0x1405478C0: not set since the call at 0x1405B64AB
- 0x1405B64D5 in 0x1405478C0: not set since the call at 0x1405B64C2
- 0x1408AF64F in 0x14083E1B0: not set since the call at 0x1408AF63F
## 0x14120FBD0 arg 0
- 0x14129326F in 0x14120E660: not set since the call at 0x14129323D
- 0x141295051 in 0x1412103B0: not set since the call at 0x14129501F
## 0x14120FBD0 arg 1
- 0x14129326F in 0x14120E660: not set since the call at 0x14129323D
- 0x141295051 in 0x1412103B0: not set since the call at 0x14129501F

# Added 18:00 UTC
Wanted next: 0x140080280 arg 0 (0x140082070 is EQUAL with it, fix/140082070.cpp; about 35 open functions call it) and
0x140519060 args 1 and 2 (0x1404AAB10, fix/1404AAB10.cpp; that one then still has matcher case 3, the loop padding).
0x140080280 is recorded; its first parameter is a FILETIME by value that it fills before it reads it. No call site sets rcx for it:
the two "WRITTEN" lines below are leftovers, a string capacity constant and a reference count, not arguments.
More for matcher case 1 (a je that stays long): 0x1403E1460, 0x1400D2000 (also case 3), both in fix/.
## 0x140080280 arg 0
- 0x140066959 in 0x140061450: not set since the call at 0x140066949
- 0x140066D94 in 0x140061450: not set since the call at 0x140066D84
- 0x140066DD6 in 0x140061450: not set since the call at 0x140066DCC
- 0x140090FEC in 0x140080350: not set since the function start
- 0x1400923E3 in 0x140081590: not set since the call at 0x1400923AC
- 0x140092D06 in 0x140082070: not set since the call at 0x140092CED
- 0x140093749 in 0x140082A00: not set since the call at 0x140093741
- 0x14009441C in 0x1400837C0: not set since the call at 0x1400943FE
- 0x14009469A in 0x140083990: not set since the call at 0x140094678
- 0x1400B1940 in 0x1400A0870: not set since the call at 0x1400B1936
- 0x1400B77F5 in 0x1400A3400: not set since the call at 0x1400B77EB
- 0x1400F9771 in 0x1400DD710: not set since the call at 0x1400F9767
- 0x1400F995F in 0x1400DD710: not set since the call at 0x1400F9955
- 0x140146150 in 0x1401205F0: not set since the call at 0x14014613C
- 0x140146226 in 0x1401205F0: not set since the call at 0x14014621C
- 0x14014EB82 in 0x140123720: not set since the call at 0x14014EB56
- 0x14014F20B in 0x140123B70: not set since the call at 0x14014F1CC
- 0x140159D0B in 0x14012EB10: not set since the call at 0x140159D02
- 0x140159E8C in 0x14012EE30: not set since the call at 0x140159E83
- 0x140159F7A in 0x14012EE30: not set since the call at 0x140159F51
- 0x14015A373 in 0x14012F310: not set since the call at 0x14015A362
- 0x14015A40D in 0x14012F3C0: not set since the call at 0x14015A403
- 0x14015A461 in 0x14012F3C0: not set since the call at 0x14015A456
- 0x1404C666C in 0x14047A600: not set since the call at 0x1404C6662
- 0x1404C6F92 in 0x14047AF60: not set since the call at 0x1404C6F88
- 0x1404CFF86 in 0x140482F90: not set since the call at 0x1404CFF73
- 0x1404D8144 in 0x14048B9B0: not set since the call at 0x1404D813A
- 0x1404E6E5F in 0x140499950: not set since the call at 0x1404E6E55
- 0x1404E8E24 in 0x14049C400: not set since the call at 0x1404E8E18
- 0x1407C4F36 in 0x140754270: WRITTEN by movabs rcx, 0x800000000000000f at 0x1407C4ED0
- 0x1407C5E41 in 0x1407C5E20: not set since the function start
- 0x1407C6738 in 0x1407C6650: not set since the call at 0x1407C672B
- 0x1407C7259 in 0x140756670: not set since the call at 0x1407C7250
- 0x1407CAAC2 in 0x140759C80: not set since the call at 0x1407CAAB8
- 0x1407CAF65 in 0x140759E70: not set since the call at 0x1407CAF5B
- 0x1407CAFAD in 0x140759E70: not set since the call at 0x1407CAFA3
- 0x1407CB4C1 in 0x14075A470: not set since the call at 0x1407CB4B8
- 0x1407CB77B in 0x14075A9E0: WRITTEN by lea ecx, [rax + 1] at 0x1407CB750
- 0x1407CBB80 in 0x14075AD70: not set since the call at 0x1407CBB76
- 0x1407CC285 in 0x1407CC1C0: not set since the call at 0x1407CC271
- 0x1407CC2D0 in 0x1407CC1C0: not set since the call at 0x1407CC2C5
- 0x1407CC4A2 in 0x14075B530: not set since the call at 0x1407CC484
- 0x140CE2B48 in 0x140C620C0: not set since the call at 0x140CE2B1C
- 0x140D08023 in 0x140C85720: not set since the call at 0x140D0801A
- 0x140D471DE in 0x140CC31C0: not aligned
- 0x140D47D82 in 0x140CC3F70: not set since the call at 0x140D47D78
- 0x140D4B3F4 in 0x140CC75D0: not set since the call at 0x140D4B3EA
- 0x140D4B42C in 0x140CC75D0: not set since the call at 0x140D4B40D
## 0x140519060 arg 1
- 0x140518E26 in 0x1404AAB10: not set since the call at 0x140518E10
## 0x140519060 arg 2
- 0x140518E26 in 0x1404AAB10: not set since the call at 0x140518E10

More for the loop padding (case 3), this time after the static's initialiser is moved (tools/pgo.py): 0x140161690 and 0x1404B9540
(fix/). Ours pads the loop head again at its new place (11 and 10 bytes), the original leaves it unpadded. Both loops are short
(24 and 20 bytes) and have 2 and 5 bytes of padding in the unit build, so the compiler seems to skip a padding that costs too much
for a short loop, also in ordinary code (see 0x1400D2000).

Wanted Dec 22 18:15 UTC (released functions that are equal but for these; call sites below):
## 0x1405599E0 arg 0
- 0x1405BE5D7 in 0x14054F970: not set since the call at 0x1405BE5C1
- 0x1405C875C in 0x140559AD0: not set since the call at 0x1405C8749
- 0x1405C877B in 0x140559AD0: not set since the call at 0x1405C875C
- 0x140604F56 in 0x140595F50: not set since the call at 0x140604EEA
## 0x140557D50 arg 0
- 0x1405BCAD7 in 0x14054DE70: not set since the call at 0x1405BCAC1
- 0x1405C6AC1 in 0x140557E30: WRITTEN by lea rcx, [rbx + rbx*4] at 0x1405C6AB0
- 0x1405C6AE6 in 0x140557E30: not set since the call at 0x1405C6AC1
- 0x140603EE7 in 0x140594F00: WRITTEN by lea rcx, [rbx + rbx*4] at 0x140603EA1
## 0x140558C40 arg 0
- 0x1405BD9F7 in 0x14054ED90: not set since the call at 0x1405BD9E1
- 0x1405C79DC in 0x140558D50: not set since the call at 0x1405C79C9
- 0x1405C79FB in 0x140558D50: not set since the call at 0x1405C79DC
- 0x140604248 in 0x140595240: not set since the call at 0x1406041DA
## 0x1402589C0 arg 0
- 0x1402A0FAB in 0x140258A90: not set since the call at 0x1402A0F88
- 0x1402A154B in 0x1402592D0: not set since the call at 0x1402A151E
- 0x1402A2476 in 0x14025A0A0: WRITTEN by movsxd rcx, dword ptr [r8 + rax] at 0x1402A2403
0x14054F970, 0x14054DE70, 0x14054ED90 are EQUAL with the first three; 0x1402592D0 has equal bytes with 0x1402589C0 arg 0 (names to tidy).
## 0x1402EEF70 arg 0
- 0x140462D6D in 0x140417500: not set since the call at 0x140462D4F
- 0x140483F10 in 0x140438770: not set since the call at 0x140483ECF
- 0x140495EA1 in 0x14044A050: WRITTEN by movsx ecx, word ptr [r14 + r12*2 + 0x90] at 0x140495E76
- 0x140497C28 in 0x14044C190: WRITTEN by sub ecx, eax at 0x140497C0A
- 0x140499687 in 0x14044DCA0: WRITTEN by movsx ecx, word ptr [rbp + r12*2 + 0xa8] at 0x140499658
- 0x1404A6526 in 0x1404A6390: WRITTEN by mov ecx, dword ptr [r15] at 0x1404A6513
- 0x1404A671C in 0x1404A6390: not set since the call at 0x1404A66F4
- 0x1404A8F9D in 0x1404A8F20: WRITTEN by movzx ecx, byte ptr [r8 + 0x3c] at 0x1404A8F52
- 0x1404B358E in 0x1404677A0: not set since the call at 0x1404B356C
- 0x1404B35F4 in 0x1404677A0: not set since the call at 0x1404B35DA
0x140417500 is EQUAL with it (source: fix/140417500.cpp); the callee's rcx is written before any read.
