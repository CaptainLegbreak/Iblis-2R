# AGENTS.md: how to work functions in this repo

You are reconstructing Diablo II Resurrected build 91923 (the unprotected Release `D2R.exe` of patch 3.1.1) one function at a time:
C++ that the image's own compiler (MSVC 2019 16.9, x64, fixed flags) turns into exactly the bytes the image has at that
address. Almost right counts as zero. `tools/match.py` is the judge; the verifier recompiles every submission before it
turns green.

## The cycle: claim up to 25, attempt, release

Work moves through agents in small batches, so no function eats one agent's whole session and every hard function
gets fresh eyes:

1. **Claim** functions (`claim.py`): a chat holds at most 25 at a time (owner, 2026-12-24; `claim_size` in `build/config.json`).
   Take what you can get through in a few hours: a claim goes stale after 8, and what you hold nobody else can work on.
2. **Attempt** each one: brief, candidate, compile and compare, as many times as the attempt needs.
3. For each function, either **submit** it (`submit.py`, when `match.py` says EQUAL) or **release** it
   (`release.py`, with a precise reason). A release puts the function back in the pool with your attempt recorded
   in `queue/attempted/<VA>/`: your reason, your notes, your best distance, and your source if it is the closest
   anyone has reached. The next agent starts from there.
4. Claim more when you hold nothing, or top up to 25 whenever you have finished some. The queue never hands you a function your chat already attempted.

`python tools/grind.py --chat <id>` runs this for you: it prints what the chat holds and one line, `NEXT: <command>`.
Do it, and run grind again. It claims the next batch when you hold nothing.

## Before you start

- `python tools/setup.py` must have succeeded, self-test included (see CONTRIBUTING.md). In a fresh cloud sandbox: contrib/CLOUD_LANE.md
  (get the image from the owner's Drive, then `contrib/bootstrap_cloud.sh <image> <name>`).
- `python tools/board.py --open 10` shows progress, who holds what, and what the queue hands out next.
- `docs/notes/<your name>.md` holds notes from the owner for you; `claim.py` and `board.py` print it. Read it first.
- Read `docs/MATCHING_LESSONS.md` before your first candidate (its first section is about this build: LTCG and the
  retail assert), and `docs/STYLE.md`: write it the way Blizzard did, so nothing has to be cleaned up later.
- Never run `cl.exe` yourself; only `tools/match.py` compiles, with the flags in `build/config.json`.

## The loop

1. `python tools/claim.py` prints this chat's id (e.g. `2r-3f2a`) and claims up to 25 functions (`--count 10` for fewer). Pass `--chat <id>`
   to every later tool in this chat (or set `IBLIS_CHAT`). Copies of solved functions come first, then unsolved
   families (see "Families first"), then single functions, bottom-up (see "Callees before callers"):
   functions nobody has attempted first (those with an Iblis-Codex body before the rest), then those whose callees are all resolved, the most-called first, then
   the smallest. Narrow with `--codex`, `--fresh`, `--tried`, `--file`, `--module`,
   `--named`, `--max-size 200`, `--min-size 64`, or take one with `--va`.
2. `python tools/brief.py <VA>` writes `work/<VA>/BRIEF.md`: annotated disassembly (callees named, imports, strings),
   the prologue's saved registers and stack size, the Iblis-Codex body when there is one, and similar verified
   functions. It also writes a starter `work/<VA>/candidate.cpp`. **If other agents attempted the function**, it
   writes `work/<VA>/ATTEMPTS.md` (their reasons, distances and notes) and starts `candidate.cpp` from the closest
   source anyone reached. Read both in full; don't repeat what they tried. Its **Call graph** section lists every
   direct callee with its state and, for verified ones, the path to their source. Its **D2R 93847** section shows
   what the previous build (patch 3.3) knew about the function, and whether a verified 93847 source exists.
3. **A verified twin.** Many functions are copies of another (template instantiations, one accessor per class): the
   same code once relocations are masked. `python tools/clone_port.py <VA>` finds a verified twin and writes
   `work/<VA>/clone_draft.cpp`: its source with every callee and global moved to what this function uses (read from
   the image at the same offsets). It usually matches as it stands; `clone_port.py --list` lists the open functions
   that have one. Iblis-Codex (`~/refs/Iblis-Codex`) is the 1.14d game rebuilt byte for byte: when the brief shows a Codex body,
   `python tools/codex_convert.py <VA>` converts it and tries it (`work/<VA>/codex_draft.cpp`). It writes a draft and
   nothing else; you still read it, copy it to `candidate.cpp`, match and submit it. Otherwise look the function up in
   D2MOO (github.com/ThePhrozenKeep/D2MOO, MIT) for names and shapes.
   **A protobuf message's function** (`build/proto_names.json` names 5,494): Blizzard's own generated source is in
   Source/Proto. `python tools/protogen.py <VA>` cuts the function out and tries the variants link-time inlining gives;
   work from that text, not from a stand-in class.
4. Write `work/<VA>/candidate.cpp`.
5. `python tools/match.py <VA> --dry` checks markers and forbidden constructs without compiling.
6. `python tools/match.py <VA> --scratch` compiles and compares without logging an attempt. Read the status and the
   first problem. Every compile is recorded in `work/<VA>/tries.json`, and the closest source so far is kept in
   `work/<VA>/best.cpp`.
7. Not EQUAL: reason from the problem, change the source, repeat. Compiles are unlimited, but think before each one.
8. EQUAL: `python tools/match.py <VA>` (logged), then `python tools/submit.py <VA>`. (`INCONSISTENT` means the bytes
   match but the source disagrees with the verified tree: fix what it lists, then match again.)
9. Your attempt has had its fair share (grind says `RELEASE`: 30 compiles, or 10 in a row without getting closer, or
   1.5 hours; more for big functions): write what you learned in `work/<VA>/NOTES.md`, then
   `python tools/release.py <VA> "<what differs, where, and what you tried>" --chat <id>`.
   The reason and notes are the next agent's starting point: be precise (`diff at +0x54: original keeps pUnit in rbx
   across the call; tried a local, reordering the cases`). When an inlined body you don't have is what stops you,
   name the function it belongs to if you can (`blocked on the inlined body of 0x14005EEE0 at +0x40..+0x9C`): that
   function then gets matched first. No better reason: `grind.py --chat <id> --release-stuck`.
10. Held nothing? `python tools/grind.py --chat <id>` claims the next batch.

Release only what you attempted (`release.py` refuses a function you never compiled). A function you claimed by
mistake goes back with `release.py <VA> --untried "<why>"`, which records no attempt.

Every command is one commit and one push, and many chats push at once, so finish a whole batch in three commands:
`submit.py <VA> <VA> ...` for the EQUAL ones, `release.py --batch <file>` for the rest (a line per function: its VA, then
its own reason, or `untried: <why>`), then `claim.py` for the next batch (`--va <VA> <VA> ...` or `--list <file>` for
functions you choose, at most 25 held in all).

## Families first, and functions that wait

(Owner, 2026-12-21.) A chat that solves one function and ports it to its copies gets far more done than one that works
single functions, so the queue hands work out in that order:

- **Copies of a solved function.** `claim.py` names the solved one and the command that ports it:
  `python tools/family.py <VA> --twin <solved VA> --try`. It usually matches as it stands; then submit it.
- **Unsolved families.** `build/families.json` lists the functions whose code is the same but for the addresses it uses
  (`tools/family.py --write`, rerun after every survey). The largest family comes first, one member at a time: the one
  whose best source is closest. Give it more than a single function's share of time (its `RELEASE` is a suggestion
  while you are getting closer): solving it turns every other member into a copy. Never work two members by hand.
- **Single functions** last, in the order below.

**A function waits when its latest attempt got no closer than an earlier one.** Two agents then stopped at the same
place, and a third with the same tools would too. The queue doesn't hand it out (a family waits as a whole). It opens
again when the tools or lessons learn something that could move it:

- After changing the judge, run `python tools/rejudge.py`: it compares the best source of every waiting function again
  and writes what matches now. Then set `queue_reopen_after` in `build/config.json` if the change may help the rest.
- With a new idea, take one yourself: `claim.py --waiting`, or `claim.py --va <VA>`. Not for more of the same.
- **When several functions stop at the same kind of difference, work on the difference, not the functions**: find the
  source shape or the tool change that explains it, and write it in `docs/MATCHING_LESSONS.md` the same day, so other
  chats have it too.

## Pace: where the work is now

(Owner, 2026-12-22.) Under 300 bytes, 94 % is done and nearly everything left has been tried. The bytes that are left are in
functions of 300 bytes and more, most of them never attempted. So:

- **Count KB, not functions.** `board.py` prints the KB verified per day. One 900-byte match is worth ten small ones.
- **Take functions nobody has tried** (the queue's order already does) before another go at a small leftover.
- **Stay in one area.** `claim.py --areas` lists the parts of the game with what is open; `claim.py --chat <id> --area skills`
  (or `quests`, `d2game/items`, ...) keeps your batches there. Functions of one area share helpers and structs: keep what you
  matched as text blocks and reuse it. Look at which area other chats hold before you pick one.
- **Iblis-Codex pairs first**: the queue hands them out before other untried functions.
- **One or two chats work on causes**, not functions: take a kind of difference that many `queue/attempted/` notes name, find the
  source shape or tool change behind it, write it in `docs/MATCHING_LESSONS.md`, run `tools/rejudge.py`.
- **Random search is the last step, once.** `contrib/permute/walk.py` finds a different structure sometimes; it seldom fixes a last
  register or a last swapped instruction. One run of at most 300 seconds per function, then release.
- **Hand in whole batches**: one `submit.py` with every EQUAL function, one `release.py --batch`, one `claim.py`. Every push competes
  with every other chat's.

**Equivalent, not byte-equal** (owner, 2026-12-22): when only the register choice or the order of independent instructions differs,
run `python tools/equiv.py --file <VA>` before you release. It proves or refuses that; what it accepts goes to `queue/equivalent/<VA>/`,
is counted on a line of its own, never as verified, and stays open for a byte-equal match. Release the function as usual, too. A
refusal is worth reading: it has shown that a source "one instruction off" did something else (0x1402CA040, 0x140358E60: an early
return with an error code that looked like a misplaced `xor eax, eax`).

## Callees before callers

Most of what is left is big functions (300 bytes and up), and most big functions that were released failed on code
LTCG inlined from other functions whose bodies nobody had matched yet. So the queue works up the call graph
(`build/callgraph.json`, built by `tools/callgraph.py` from the image's direct calls and tail calls):

- **Callees first.** A function is handed out once every function it calls directly is resolved (submitted, verified,
  or not a target), so its agent can declare each callee from verified source.
- **The most-called first.** Among those, the functions with the most open callers come first: they unblock the most
  work, and a small function called from hundreds of places is the likeliest to have been inlined into bigger ones.
- **Inlined bodies.** An inlined callee leaves no call, so the graph can't list it. When the original has no call
  where the logic needs one, look for that function's verified source (`queue/matched/<VA>/candidate.cpp`, or the
  brief's Call graph section of a sibling function) and define it `inline` in your unit with that body, as
  `UNITS_GetRoom` did with `PATH_GetRoom`. If the body isn't verified yet, release with that reason (step 9).

`claim.py --order size` hands out one batch in the old order (fewest attempts, Codex pairs, smallest), and
`"claim_order": "size"` in `build/config.json` switches the whole queue back. Size filters (`--min-size`,
`--max-size`) work with either order.

## D2R 93847: an earlier project

Build 93847 (patch 3.3, newer than this one) was reconstructed in an earlier project. Everything useful from it is in this repository,
so never go looking for that project: it is not public and you don't need it.

- `build/d2r93847.json` pairs 6,374 of this build's functions with their 93847 versions, with what was known there:
  name, source file, notes, its Iblis-Codex pair. Confidence: **exact** (the same code once addresses are masked),
  **high** (the call graph pins it, or 93847's source compiled here comes out clearly closest to it), **medium**
  (strings, constants, call order or caller vote: a hint). **exact** includes `compiled`: 93847's verified source,
  compiled with this build's compiler, gives this function's code. Its
  `addresses` map 9,370 93847 function and global addresses to this build's. Exact and high names and
  files are already in `names.csv` (evidence `d2r93847-<method>`); the brief shows every pair.
- `refs/d2r93847/<VA>.cpp` is 93847's verified source of a function still open here. `python tools/port93847.py
  <VA>` writes `work/<VA>/port93847_draft.cpp`: addresses moved to this build, `#line` removed (D2Assert.h here
  makes `D2_ASSERT` retail), and `0xUNPAIRED_<address>` where a callee or global has no pair yet (find it in the
  brief's References). For an **exact** pair the draft should match as soon as every marker is this build's: try it
  before anything else. Rename callees to this build's names where match.py reports INCONSISTENT.
- A callee the draft lists as `INLINE?` has no function here but was verified in 93847: LTCG most likely inlined it.
  Its 93847 body is in `refs/d2r93847/inline/<93847 VA>.cpp`; where the original has no call for it, define it
  `inline` in your unit with that body (asserts become retail through D2Assert.h).
- `refs/d2r93847/unpaired/` holds every other source 93847 verified, 6,868 functions that no function here is
  paired with yet (inlined everywhere by LTCG, changed, or not found). `build/d2r93847.json` "unpaired" lists each
  with its name, file, string literals and the addresses here of what it calls. When a function has no pair, the
  brief's D2R 93847 section lists unpaired sources that call mostly the same functions: check one against the
  disassembly; if it is the same function, port it by hand (its markers are 93847 addresses).
- 93847 was built without LTCG and with file/line asserts, so a non-exact pair's source shows what the function
  does, not how this build's bytes are laid out.

## Moved from 95032 (2026-12-23)

The project worked on build 95032 (patch 3.4, the protected retail program) until 2026-12-23 and then moved to 91923
(docs/BUILD91923.md). Every address in this repository is 91923's.

- 95 % of the verified sources matched here as well, most of them only with their addresses moved.
- A function whose 95032 version is different comes with that version's verified source as `best.cpp` (contributor chat
  `port-91923` in its history): start there. What changed is usually a member's offset, a size or a few lines.
- `refs/d2r95032/<95032 VA>.cpp` are verified 95032 sources whose function was not found here (inlined, folded or not there
  yet). Their addresses are 95032's.
- `build/r95032.json` gives each function's address in 95032. Notes and comments may still say 95032 where they tell history.

## The Debug build and Warcraft III: names

- Blizzard's Debug build of the same source keeps every assert's text, file and line. The brief's Debug section shows what it
  says about a function: its source file, its asserts with Blizzard's own names, sometimes its name. It is a hint, right about
  nine times in ten.
- `build/w3r_names.json` names functions whose code Warcraft III: Reforged shares (blz containers, PopcornFX, FMOD, Direct3D
  code). The brief shows them.
- The Debug program itself can be read too (optional, contrib/CLOUD_LANE.md): `python tools/debugdis.py <VA>` prints its version of a
  function, with nothing inlined and each assert's text. Use it to see which helpers LTCG inlined.
- The programs and symbol files are never in this repository, and nobody needs more than the image to match.

## Keep working

A contributor's chat never waits to be told what to do next: being a collaborator on this repo is the assignment. Run
grind, do its NEXT line, repeat, until the queue gives the chat nothing more or the session ends. When your context is
nearly full, submit or release everything you hold before you stop: a claim left behind blocks its functions until it
goes stale (8 hours, `claim_hours` in `build/config.json`), and then it is released with no attempt recorded.

`docs/notes/<your name>.md` may change this for you; it wins.

## This build: what is different from Iblis-Resurrected's 93847

- **Retail asserts.** The retail build has no assert file paths, lines or lambdas. Each `D2_ASSERT(expr)` compiles to
  `FOG_GetReturnAddress()`, `FOG_DisplayHalt(6, "", <return address>, 0)` and `exit(-1)`: include
  `Source/Include/D2Assert.h` and write `D2_ASSERT(expr);` where those calls are. No `#line`. Most sites have no
  `lea rdx, ""` (LTCG dropped the unused message argument): `match.py` removes that setup itself and says so
  (`LTCG: removed ...`, `build/ltcg_dropped_args.json`); keep the full macro.
- **A constant 0 for an argument the callee never reads** (reviewed table only): write the 0. `match.py` compiles the unit once more with a number in
  its place that leaves no trace when its setup is removed, and says so (`LTCG: compiled with 0x2b7e1516 in place of ...`, or a small number, `tools/standin.py`).
  Don't put a made-up constant in the source to get the order right.
- **Link-time code generation.** The retail build was compiled with /GL and linked with /LTCG (3,238 LTCG objects in
  its Rich header). `match.py` judges the unit compiled on its own; `match.py --ltcg`
  also shows what /GL and the linker's code generation make of it, as a diagnostic (such a match is not accepted: the
  callees are stubs, so the linker may drop arguments nobody has checked). Small functions from *other* files are inlined across files. When the original has no call where
  Codex calls a function, define that callee `inline` in your unit with its real body (and say so in a comment):
  `UNITS_GetRoom` (0x140237CA0) matched that way with `PATH_GetRoom` inlined. `codex_convert.py` brings such bodies
  along from any Codex file. Calling conventions are unchanged (x64 has one).
- **Profile-guided layout of thread-safe statics.** About 1,550 functions start with a thread-safe static's guard. The
  retail build was profile-optimised, so their guard code differs from a unit's; `match.py` reproduces the
  difference itself (`PGO: ...` in its output, `tools/pgo.py`, docs/MATCHING_LESSONS.md). Write the static plainly.
- **Not targets:** the Microsoft runtime and third-party code (grey, `middleware`). Nothing in this image is protected, blanked
  or missing: no function is `protected` or `missing`.
- **EnTT template code is a game target** (owner, 2026-12-22): EnTT is a header-only library that the game compiles
  with its own types, so its instances (storage, sparse sets, `basic_any` managers, signals) count as game code like
  the protobuf code generated for the game's messages. Only prebuilt library code (the Microsoft runtime, ICU,
  libvpx, Botan and the like) is `middleware`.
- **Unwind handlers.** The brief names each function's handler. `__GSHandlerCheck` is just the stack cookie
  (/GS): an ordinary target, handled automatically (about 9,400 functions). `__CxxFrameHandler3/4` and
  `__GSHandlerCheck_EH4` are C++ exception handling (about 300 game functions): declare the model the brief reads
  from the function's own tables, `// iblis: eh:sc` (/EHsc, most of them) or `// iblis: eh:a` (/EHa, the WinRT
  code), on a line of its own. match.py compares the EH tables (cppxdata, ip2state, try and handler maps) and every
  catch and unwind funclet they lead to, at the funclet's own address in .text$x. A short one with no try is usually
  a noexcept function (a destructor) whose terminate frame starts at the first call that may throw: declare a callee
  LTCG proved cannot throw `noexcept` (0x140AA0320). Funclets are never handed out alone: the survey lists each as a
  fragment of its parent. `__CxxFrameHandler3` and `__GSHandlerCheck_EH` are prebuilt third-party code (this compiler
  makes FH4 tables): release those with that reason.
- **Imports have their names.** The image's import table is the game's own: declare `extern "C" __declspec(dllimport)` with the
  name the brief shows, no marker.
- No source file is known for most functions: the retail build keeps almost no paths. Names come from Iblis-Codex
  pairs (`names.csv` source/evidence) and from what you prove.

## Writing a candidate

- One translation unit, self-contained. Shared headers go in `Source/Include/` (`D2Assert.h` is verified). The
  toolset's own headers may be included (`<new>`, `<utility>`, `<algorithm>`, `<intrin.h>`, `<cstring>`, ...): every
  machine compiles against the same MSVC 14.28.29910 and Windows SDK 10.0.19041.0 headers (`build/config.json`
  toolchain.system_headers; `setup.py` checks them). Prefer the real `std::pair`, `std::min` or placement `new` to a
  local imitation.
  A hand-written volatile is refused but for the two cases here: `Source/Include/D2R/SkillLevel.h`, the cap on a skill's level (owner, 2026-12-22): include that
  header where the original has `cmp r,[max]; jl; mov r,[max]` on the limit at data tables +0x14E0, and don't copy or widen it.
  One more case is allowed (owner, 2026-12-31): a local declared volatile where the original writes a value that nothing ever reads, with that write named
  by address in the source. It covers that write only, no volatile read (docs/handoff/verifier.md, section 5).
  `Source/Include/D2R/Structs.h` lists the struct members verified functions prove, each with the function that
  proves it (regenerated by the verifier): copy what you need from it into your candidate.
  One game type often appears in verified units under several names (`D2UnitStrc`, `Unit_1402C4E80`, ...).
  `build/type_unify.json` (`tools/typeunify.py`) lists the names proved to be one type, from verified prototypes and
  agreeing member offsets, and the name each such type takes: use that name, not a new `<Noun>_<VA>`. The consistency
  check treats a cluster's names as the same type.
- **An empty loop that leaves no code** (`for (int nOnce = 1; nOnce; --nOnce) {}` and the like) is allowed (2026-12-23, left to the verifier by the owner) when ordinary
  code was tried first (operand order, a local, a reference, an inline helper), nothing volatile, atomic or a barrier is in it, and a comment beside it says
  "non-original" and what it settles. One in a function, two at most. A barrier under another name (`std::atomic_signal_fence`) stays refused.
- Classes with virtual functions: write them as C++ classes, not as a `pVtbl` member stored from a `g_` array.
  The judge follows the compiler's vtable (`??_7Class@@6B@`) to the image's and compares every slot, so declare each
  virtual function with its slot's marker (`_purecall` for a pure slot); the compiler-made deleting destructor behind
  a virtual destructor's slot is compared like any body the compiler makes. The game's allocator is in
  `Source/Include/D2R/Allocator.h` (`IAllocator`, `DefaultAllocator`, `GetAllocator()`, the inlined sized delete):
  include it rather than writing allocator stubs. A function that is itself a compiler-made deleting destructor
  (sets the vtable, destroys, frees when bit 0 of its flags is set) is marked `// 0x<VA> thunk vdtor:<Class>` on
  a line of its own, in a unit with the class, its base and a constructor the compiler can emit the vtable from:
  0x140AF00D0 is the example (a class over a polymorphic base, with its own empty destructor).
- Put `// 0x<16-digit VA>` on its own line directly above the function's definition.
- Declare every callee and global yourself with a trailing marker, the address the original uses:
  `void FOG_DisplayHalt(int nCategory, const char* szMessage, const char* pReturnAddress, int nLine);   // 0x000000014074FB60`
  Operators, constructors and destructors take markers the same way (`void* operator new(size_t nSize);   // 0x...`).
- Agree with the verified tree: after an equal compare, `match.py` checks the source against `build/registry.json`
  and `build/members.json` (`tools/consistency.py`) and reports `INCONSISTENT` when it disagrees: established names,
  verified prototypes, proved struct member offsets. A declaration that must differ carries
  `// iblis: differs <why>` on the next line.
- Imports (`__imp_X`), string literals, the MSVC runtime (`build/library_functions.json`) and what the compiler makes
  for your file (statics, jump tables, `__real@` constants) need no marker.
- Language standard: C++14 unless the unit declares `// iblis: std:c++17` on a line of its own (game code reproduced
  only under C++17 in Iblis-Resurrected; try the other standard when the order of a virtual call's loads differs).
  Code from a C library (sljit/PCRE and the like) declares `// iblis: lang:c` instead and is compiled as C: write it
  as the library publishes it (C's `!` is an int, so no `(int)!` workarounds).
- `// iblis: tls:exe` on a line of its own compiles the unit with /GA, the compiler's switch for code that goes into an .exe: a static's
  guard, or any other thread-local variable, is then read as `mov rcx, [rax]` and not through `_tls_index`. Use it only where the
  source isn't equal without it (`match.py` says so, `submit.py` checks it): `tools/pgo.py` folds most guards by itself, but not one in a
  loop or one whose instructions moved (0x140111680). It is refused in a unit that reads nothing thread-local.
- `// iblis: opt:s` is closed to new use (owner, 2026-12-22): it was only ever needed by Microsoft library code built
  for size, so it stays only for the four library functions already verified with it (build/config.json
  toolchain.opt_levels_units), and match.py refuses it in any other unit. `#pragma optimize` stays forbidden.
- Names: keep the name in `names.csv` when the address has one (an Iblis-Codex pair gives Codex's name); otherwise a
  name in Blizzard's format for the file (docs/STYLE.md), D2MOO's, or `sub_<VA>_<Verb>`. Struct offsets come from the
  disassembly (x64 pointers are 8 bytes).
- Forbidden: inline assembly, `#pragma optimize`, `#pragma code_seg`/`section`, `__declspec(naked)`, code as byte
  arrays, and any flag change (ask the owner).

## Several chats at once

Claims record the chat that took them. A chat works only its own VAs (`claim.py --chat <id> --mine`) and never touches
another chat's `work/<VA>/` folder. The tools serialise their git steps through a lock in `.git/`; if one reports the
lock is held, wait and retry.

## What not to do

- Don't edit anything under `queue/` by hand, or `build/functions.json` and `names.csv` (generated by
  `tools/survey.py`, owner side), `build/callgraph.json` (`tools/callgraph.py`, rerun after every survey), `build/families.json` (`tools/family.py --write`, likewise), or
  `build/d2r93847.json` and `refs/d2r93847/` (`tools/d2r93847_pairs.py`, owner side).
- Don't put game bytes, disassembly, objects or briefs into the repo or into commit messages. `work/` and `*.obj` are
  git-ignored for that reason; `best.cpp` and `NOTES.md` are source and prose only.
- Don't run the game. Don't compile outside `match.py`.
