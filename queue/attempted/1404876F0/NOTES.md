
## 2r-ai7z (claude), 2026-12-24 00:15:05Z

Uber Diablo's AI (AI table 147). It is Diablo's (0x1404863B0, matched) with one step in front of the action: it counts the other Pandemonium
bosses and the demons near its target and near itself (0x1404155A0), and when it is alone it has 0x1404A2E60 pick a player and spawns a
monster 711 there.

candidate.cpp / best.cpp gives the image's code. match.py says "ours is 2718 bytes, the original is 2720" because of tools/ltcg.py, not the
source: in the unit build the jump table lies on a multiple of 4 by itself (0xA6C), so there is no `nop` before it, and strip() only makes
that padding again where there was one. After the three removed setups (16 bytes) the code ends at 0xA5E and the image has a 2-byte nop.
With this added in strip()'s layout loop, before `if ins.address in bare and want is not None:`, a private copy says EQUAL:

        if tstart is not None and not tpad and ins.address == tstart:
            layout.append((None, None, ('pad', 4, 0)))
            at += _pad_bytes(at, 4, 0)
            old_slot[ins.address] = len(layout)

tools/ was not changed on main: it is the owner's decision. Submit this source as it is once that is in.
