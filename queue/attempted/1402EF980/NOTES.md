
## 2r-lanes0406-esk (esk), 2026-12-20 00:17:02

# LinkMazeRooms source-led fresh leaf
Complete primary Maze.cpp300 and DrlgRoom.cpp382 establish directional placement and strict non-overlap tests. Current full body has no direct calls, and actual three inputs are (newRoom,sourceRoom,direction), reversed from classic source. Modern local extension computes aggregate level bounds, exempts IDs107/28, and rejects width/height beyond Level2C/30. All eight directional cases, orthogonal-list rectangle tests, and level-room skip rules retained. Full named Coord60 and established Room/Level fields; no unknown helper bodies.

First full source652/native676. Forceinline on actual local bodies inert652 (no helper parity claim). Changing labelled integer Max/Min to new-value-first tie-inclusive comparison restores native length676 and all seven switch-data fragments compare EQUAL, but167 bytes differ in remaining bounding-box accumulator and register/save phase. No full EQUAL; no private helper adoption into callers. Native preserves original newRoom RCX across body, source remains ordinary volatile entry with no fabricated clobber contract. Do not omit cleanup argument in2F00D0. No qualifiers, flags, padding, extra uses, or branch forcing. First faithful source archivedfirst652.cpp; current676 source retained.
