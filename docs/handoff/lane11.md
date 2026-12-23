# Lane 11 handoff (chat 2r-l11q), 2026-12-23

168 functions submitted, every one EQUAL in the plain unit build, all pushed. The last is 0x140F88E00 (10.6 KB). No claims are open.
These are working notes: check anything you rely on. Sources that are close, and the drafting tool, are in `contrib/classreg/`.

## The job: PopcornFX class registrations

About 60 functions that call 0x1407ECE20 each describe one class: allocate a 0x40 byte class record, add its members one after another, set each
member's settings, register it. The whole function is one chained expression. 43 are submitted. The forms are in docs/MATCHING_LESSONS.md under "PopcornFX
class registration", "PopcornFX arrays" and "PopcornFX class registration, the rest" (lane 11's three sections). Read those three first.

### The drafting tool
`python3 contrib/classreg/lib/make.py 140F88E00` reads the members and settings out of the image and writes a compiling draft to `work/<VA>/cur.cpp`, with its
distance. Then:
- `lib/full3.py VA` tries the usual constructor orders and saves the best as `work/<VA>/fu.cpp`. It takes up to a minute.
- `lib/cmp.py VA fu` shows the lines that differ, `lib/rd.py VA fu` the same with registers and stack offsets masked, `lib/cnt.py VA fu` the counts.
- `lib/dec.py VA` prints what was read from the image. `lib/full.py` is the builder: `lists()` list members, `text()` text settings, `late()` and `tidy()` the parts
  the compiler no longer inlined, `starts()` infinite start values.
- `scripts/ship.sh VA fu` compares with match.py and takes over the prototypes the tree already has. The scripts have this sandbox's paths and chat id in them; change those.

### What is left, best first
| function | bytes | state |
|---|---|---|
| 0x140F8E960 | 10,232 | draft holds only the first quarter (405 of 1,768 instructions): find where `dec.py` stops reading, then as 0x140F88E00 |
| 0x140FA34E0 | 11,222 | `full.py` `plan()` fails: one value given to 0x140F072E0 is a call's result (a tuple there). Handle that, then as 0x140F88E00 |
| 0x140F97FE0, 0x140FAB830 | 9,748, 12,125 | the same `plan()` failure |
| 0x140F62F10 | 11,327 | draft compiles, 1,899 instructions for 1,992 and a frame of 0x22D0 for 0x4290: the original stops inlining much earlier than the draft assumes |
| 0x140F87220 | 5,689 | draft fails to compile: `g_0000000141DE7278` and `sub_00000001407E3030` need declarations |
| 0x140F54B60 | 16,498 | draft compiles, far off (3,725); not looked at |
| 0x140F9EC30 | 4,351 | 4 lines: two loads in the inlined 0x140F072E0 join have base and index the other way round |
| 0x140F77E50, 0x140F78250 | | 2 to 4 lines; class pointer and first member swap rdi and rsi. Retry with the newer ClassInfo form (lessons), which fixed that in others |
| 0x1407E8C50 | | 6 lines: three stores of its one list member come two instructions late. Same advice |
| 0x140F95BB0 | | 22 lines: in nine list members the `lea` of the type record stands one line early |
| 0x140F9C6A0 | | 28 lines: one more unused 8-byte slot at [rsp+0x20], and -1 is loaded at its first use, ours at the top |
| 0x1410483C0 | | first number member joined in place, registers of the list member differ. Older form, redo with the tool |
| 0x140F741B0 | | every member and call right; its ten list members keep the entry array's address in a register |
| 0x140F00BB0 | | every member right; the original stops inlining the settings' destructor for the last six objects |

Start from `near/140F88E00-equal-start-here.cpp`: it holds every out-of-line form with a body that is equal at its own address.

What didn't help, so don't repeat it:
- 0x140F9C6A0: moves and swaps, casts, pointer to pointer, loops, a holder, a lambda, by value or const ref or rvalue constructors, `long long` in Place (80 lines),
  noexcept or exceptions on.
- 0x140F95BB0: the traits object nested, as a base, in a holder, by reference, constructor order.
- 0x140F00BB0: padding the function with more inlined layers moves the point where inlining stops, but then the results of `With()` are given up before the
  objects built directly, which the original does the other way round. The plain class doesn't reach the limit at the right place by itself.

### Ruling on a stand-in class (coordinator, 2026-12-23 08:55 UTC)
A second class for temporaries that the original destroys out of line is allowed for these nine only: 0x140F62F10, 0x140F88E00, 0x140F8E960, 0x140FA34E0, 0x140FAB830,
0x140F54B60, 0x140F97FE0, 0x140F741B0, 0x140F00BB0. The terms:
1. First check on one of them that the plain class, with the whole source in place, doesn't make the compiler run out of its inlining budget at the same point by
   itself. If it does, use that and skip the stand-in.
2. The stand-in has exactly the same members and layout, no code of its own, and only the declared destructor at the real function's address. Use it only where the
   image has the out-of-line call.
3. Define it once in a shared helper, label it as non-original, and add the line that says it differs from the recorded declaration.
4. Submit one function first and wait until the verifier has recorded it. Then do the others. If submit.py or the verifier refuses it, don't work around it: tell the
   coordinator what it said.

Ask again before using the form anywhere else. **It hasn't been used.** 0x140F88E00, 0x140F62F10, 0x140F8E960 and 0x140FA34E0 destroy all their number settings
through 0x1407EA2B0, so there a plain declared `~IntSettings();   // 0x00000001407EA2B0` is enough. Look at the others with that in mind; 0x140F00BB0 mixes both.

## Other open work

- **Functions with the array push** (`n + 1` worked out twice, solved form in the lessons), not tried with it yet: 0x140EFBEF0, 0x1407EC4D0, 0x1407EEE50, 0x1407FBDD0,
  0x140801830, 0x140F49EC0, 0x14093FCE0, 0x140F3C250, 0x1407EA8C0, 0x140FBC6A0, 0x140933A90, 0x140F91CE0, 0x140F84700, 0x140EDFDB0, 0x140F9A930, 0x140F5DA50, 0x14092D040,
  0x140F48380, 0x1409447F0, 0x140940360, 0x140EFB6C0, 0x140EFBAD0, 0x140FD9C50, 0x140EFAED0, 0x140F600C0, 0x1410E3730, 0x1410464D0, 0x140F91F80, 0x140F6CE80.
- **Untried**: 0x140C24410, 0x140C18640, 0x140909900 (one attempt by another chat), 0x140EAF040.
- 0x1404D9AB0: one instruction, index and base swapped in `movzx ecx,[r11+rdx]`; 12 forms and 600 random variants. Source in `near/`.
- 0x1405F7240: the two constant loads of the bounds come too early. The count may only be declared volatile if the image proves it. Source in `near/`.
- 0x140D61580, 0x140D619B0, 0x140D61080, 0x140D61DE0: the order of 2 to 6 stores in a constructor. 0x140D622D0 uses the same parts.

Dead ends under today's rules:
- 0x14141BFE0: the table's first element is on a zeroed page of the image, so equal is impossible.
- The property tables that call 0x1406655A0, and 0x141287E90: they needed a barrier in the target. A compiler switch that lane 14 found (`/GA`) may free them.
- About 20 service creators at 0x14130F130-0x1413188A0: without a barrier in the target two registers stay swapped, after 30 forms and 4,000 random variants.
- 0x14043A2E0, 0x14043A4D0, 0x14043A6C0 wait for unused stack arguments 5 and 6 of 0x14032CE10. Argument 6 failed the check.

## How I worked, briefly
- Port from the nearest solved function first: `python3 contrib/lookalike.py pair OPEN SOLVED`. grep the lessons for the address before you start.
- Compile many variants as namespaces of one unit (`lib/mass.py`): hundreds in seconds.
- Make the small out-of-line callees equal at their own address first. When their bodies were right, the big function's last differences went away.
