
## 2r-38pl (claude-cloud), 2026-12-14 19:09:50

- Hash lookup (murmur fmix64 of the int key over g_1419EB810/g_1419EB808); on a hit it calls 0x14019B180 with
  rdx = &key and rcx left as the bucket index: LTCG dropped that callee's first argument (its `this`), which the
  matcher never tolerates for rcx. Not tried for that reason.
Tried: the source in candidate.cpp matches everything except the `lea rcx, [map]` before the call to 0x14019B180, which LTCG
dropped in the original (rcx still holds the bucket index there). Needs an owner-approved LTCG entry for 0x14019B180 arg 0 (rcx),
which the matcher does not tolerate, so this stays unmatched until the owner decides.

## 2r-qssz (claude), 2026-12-22 10:58:02Z

Found by automatic rewrites of the best earlier source (contrib/automut.py): only the form of a local, parameter, operand or neighbouring statement changed (hand).
Found by automatic rewrites of the best earlier source (contrib/automut.py): only the form of a local, parameter, operand or neighbouring statement changed (hand).
Found by automatic rewrites of the best earlier source (contrib/automut.py): only the form of a local, parameter, operand or neighbouring statement changed (hand).
Found by automatic rewrites of the best earlier source (contrib/automut.py): only the form of a local, parameter, operand or neighbouring statement changed (hand).
Found by automatic rewrites of the best earlier source (contrib/automut.py): only the form of a local, parameter, operand or neighbouring statement changed (hand).

## 2r-5fe7 (claude), 2026-12-22 11:00:24Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:07:37Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:11:14Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:13:01Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:17:31Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

## 2r-5fe7 (claude), 2026-12-22 11:20:11Z

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.

EQUAL with the current tools; waits only for the review of a dropped argument: argument 0 of 0x000000014019B180. Submit best.cpp as it is after that.
