# Lane 11 handoff (chat 2r-l11q), 2026-12-23

168 functions submitted, every one EQUAL in the plain unit build, all pushed. The last is 0x140F04AD0 (10.6 KB). No claims are open.
These are working notes: check anything you rely on. Sources that are close, and the drafting tool, are in `contrib/classreg/`.

## The job: PopcornFX class registrations

About 60 functions that call 0x14077BD00 each describe one class: allocate a 0x40 byte class record, add its members one after another, set each
member's settings, register it. The whole function is one chained expression. 43 are submitted. The forms are in docs/MATCHING_LESSONS.md under "PopcornFX
class registration", "PopcornFX arrays" and "PopcornFX class registration, the rest" (lane 11's three sections). Read those three first.

### The drafting tool
`python3 contrib/classreg/lib/make.py 140F04AD0` reads the members and settings out of the image and writes a compiling draft to `work/<VA>/cur.cpp`, with its
distance. Then:
- `lib/full3.py VA` tries the usual constructor orders and saves the best as `work/<VA>/fu.cpp`. It takes up to a minute.
- `lib/cmp.py VA fu` shows the lines that differ, `lib/rd.py VA fu` the same with registers and stack offsets masked, `lib/cnt.py VA fu` the counts.
- `lib/dec.py VA` prints what was read from the image. `lib/full.py` is the builder: `lists()` list members, `text()` text settings, `late()` and `tidy()` the parts
  the compiler no longer inlined, `starts()` infinite start values.
- `scripts/ship.sh VA fu` compares with match.py and takes over the prototypes the tree already has. The scripts have this sandbox's paths and chat id in them; change those.

### What is left, best first
| function | bytes | state |
|---|---|---|
| 0x140F0A630 | 10,232 | draft holds only the first quarter (405 of 1,768 instructions): find where `dec.py` stops reading, then as 0x140F04AD0 |
| 0x140F1F1B0 | 11,222 | `full.py` `plan()` fails: one value given to 0x140E82FB0 is a call's result (a tuple there). Handle that, then as 0x140F04AD0 |
| 0x140F13CB0, 0x140F27500 | 9,748, 12,125 | the same `plan()` failure |
| 0x140EDEBE0 | 11,327 | draft compiles, 1,899 instructions for 1,992 and a frame of 0x22D0 for 0x4290: the original stops inlining much earlier than the draft assumes |
| 0x140F02EF0 | 5,689 | draft fails to compile: `g_0000000141CF8068` and `sub_0000000140771F10` need declarations |
| 0x140ED0830 | 16,498 | draft compiles, far off (3,725); not looked at |
| 0x140F1A900 | 4,351 | 4 lines: two loads in the inlined 0x140E82FB0 join have base and index the other way round |
| 0x140EF3B20, 0x140EF3F20 | | 2 to 4 lines; class pointer and first member swap rdi and rsi. Retry with the newer ClassInfo form (lessons), which fixed that in others |
| 0x140777B30 | | 6 lines: three stores of its one list member come two instructions late. Same advice |
| 0x140F11880 | | 22 lines: in nine list members the `lea` of the type record stands one line early |
| 0x140F18370 | | 28 lines: one more unused 8-byte slot at [rsp+0x20], and -1 is loaded at its first use, ours at the top |
| 0x140FC40F0 | | first number member joined in place, registers of the list member differ. Older form, redo with the tool |
| 0x140EEFE80 | | every member and call right; its ten list members keep the entry array's address in a register |
| 0x140E7C880 | | every member right; the original stops inlining the settings' destructor for the last six objects |

Start from `near/140F04AD0-equal-start-here.cpp`: it holds every out-of-line form with a body that is equal at its own address.

What didn't help, so don't repeat it:
- 0x140F18370: moves and swaps, casts, pointer to pointer, loops, a holder, a lambda, by value or const ref or rvalue constructors, `long long` in Place (80 lines),
  noexcept or exceptions on.
- 0x140F11880: the traits object nested, as a base, in a holder, by reference, constructor order.
- 0x140E7C880: padding the function with more inlined layers moves the point where inlining stops, but then the results of `With()` are given up before the
  objects built directly, which the original does the other way round. The plain class doesn't reach the limit at the right place by itself.

### Ruling on a stand-in class (coordinator, 2026-12-23 08:55 UTC)
A second class for temporaries that the original destroys out of line is allowed for these nine only: 0x140EDEBE0, 0x140F04AD0, 0x140F0A630, 0x140F1F1B0, 0x140F27500,
0x140ED0830, 0x140F13CB0, 0x140EEFE80, 0x140E7C880. The terms:
1. First check on one of them that the plain class, with the whole source in place, doesn't make the compiler run out of its inlining budget at the same point by
   itself. If it does, use that and skip the stand-in.
2. The stand-in has exactly the same members and layout, no code of its own, and only the declared destructor at the real function's address. Use it only where the
   image has the out-of-line call.
3. Define it once in a shared helper, label it as non-original, and add the line that says it differs from the recorded declaration.
4. Submit one function first and wait until the verifier has recorded it. Then do the others. If submit.py or the verifier refuses it, don't work around it: tell the
   coordinator what it said.

Ask again before using the form anywhere else. **It hasn't been used.** 0x140F04AD0, 0x140EDEBE0, 0x140F0A630 and 0x140F1F1B0 destroy all their number settings
through 0x140779190, so there a plain declared `~IntSettings();   // 0x0000000140779190` is enough. Look at the others with that in mind; 0x140E7C880 mixes both.

## Other open work

- **Functions with the array push** (`n + 1` worked out twice, solved form in the lessons), not tried with it yet: 0x140E77BC0, 0x14077B3B0, 0x14077DD30, 0x14078ACB0,
  0x140790710, 0x140EC5B90, 0x1408CE470, 0x140EB7F20, 0x1407797A0, 0x140F383D0, 0x1408C2220, 0x140F0D9B0, 0x140F003D0, 0x140E5BAE0, 0x140F16600, 0x140ED9720, 0x1408BBA00,
  0x140EC4050, 0x1408D2EC0, 0x1408CEAF0, 0x140E77390, 0x140E777A0, 0x140F55980, 0x140E76BA0, 0x140EDBD90, 0x14105F460, 0x140FC2200, 0x140F0DC50, 0x140EE8B50.
- **Untried**: 0x140C24410, 0x140B9D970, 0x1408982E0 (one attempt by another chat), 0x140E2AD70.
- 0x14048D2B0: one instruction, index and base swapped in `movzx ecx,[r11+rdx]`; 12 forms and 600 random variants. Source in `near/`.
- 0x1405883E0: the two constant loads of the bounds come too early. The count may only be declared volatile if the image proves it. Source in `near/`.
- 0x140CDD320, 0x140CDD750, 0x140CDCE20, 0x140CDDB80: the order of 2 to 6 stores in a constructor. 0x140CDE070 uses the same parts.

Dead ends under today's rules:
- 0x14138D1C0: the table's first element is on a zeroed page of the image, so equal is impossible.
- The property tables that call 0x1405F5C60, and 0x141203340: they needed a barrier in the target. A compiler switch that lane 14 found (`/GA`) may free them.
- About 20 service creators at 0x141288B40-0x141292340: without a barrier in the target two registers stay swapped, after 30 forms and 4,000 random variants.
- 0x1403EE830, 0x1403EEA20, 0x1403EEC10 wait for unused stack arguments 5 and 6 of 0x1402E3B40. Argument 6 failed the check.

## How I worked, briefly
- Port from the nearest solved function first: `python3 contrib/lookalike.py pair OPEN SOLVED`. grep the lessons for the address before you start.
- Compile many variants as namespaces of one unit (`lib/mass.py`): hundreds in seconds.
- Make the small out-of-line callees equal at their own address first. When their bodies were right, the big function's last differences went away.
