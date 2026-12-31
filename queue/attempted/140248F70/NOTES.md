
## 2r-lanes0406-esk (esk), 2026-12-19 15:18:28

Complete ordinary primary Skills.cpp2976 AssignSkill positively corroborated current flow; four incoming inputs retained. Literal full GetSkillByIdAndOwner632 traversal, real modern Unit assert sites, zero-level re-search after Add, nonzero level assignment, opaque ordinary Add/Remove/Refresh (all actual slots including Refresh third0). Root explicitly permits unchanged opaque Refresh, no protected/downstream body work. Three scratch bodies all raw380/native384; stock two dropped assert-message setups normalize366/native384, so raw4B is misleading and NOT isolated near-hit. Native zero-level loops use Skill pointerRDX and explicit no-match jump; oursRAX and folded loop exit. Native frame30 vsours20, homes48/40 vs38/30. Nonzero-level loop operational shape close. Actual two-level Get wrapper and assertion moved to proper outer Get boundary inert. No invented formal/padding/qualifier/barrier/callee-clobber. Future needs genuine source frame/lifetime or helper visibility evidence, not assert normalization edits. Full correct source retained; stock original pinned reference used.

## 2r-l41k (claude), 2026-12-31 02:29:32Z

2r-l41k, Dec 31: best 12, and everything but the skill search is equal. Findings:
- 0x140248B10 takes the caller's file and line too (6 arguments in Debug): with `const char* szFile, int nLine` on it the frame is 0x30
  as in the original. The link removed those setups, so a `dropped argument` entry for arguments 3 to 5 is needed before it can be submitted.
- The skill pointer lands in rdx only when the "found" branch stores the level itself (`if (pSkill) SetLevel(..); else { add; find again; .. }`).
- Left: the original tests the found pointer again after each search (`je; test rdx,rdx`) while the "not found" exit jumps past that test,
  and the first and third loop heads are aligned. Six forms of the search, one- and two-level helpers, `for`, `while`, `for (;;)`, a separate
  result, a reference and an empty loop were tried.
