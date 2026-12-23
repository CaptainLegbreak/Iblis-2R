
## 2r-l38k (claude), 2026-12-23 21:31:46Z

# 0x1402FCBF0: Bresenham line (D2MOO PATH_BresenhamLine, D2R form with a start index)

Arguments (tStart, tTarget packed {X,Y} shorts, pOut, nDistMax, pMajorDirection, nIndex); returns the index of the
terminator (pOut[n].X = 0). The original's loops keep the 32-bit abs difference as the down-counter and compute the final
index before the loop (lea rax,[r14+rbp*4]; add ebp,count).

Generator of variants used: axis loops as `while (nCount--)` on the abs difference itself give exactly the original's axis
loops. Diagonal loops: `while (copy--)` puts dec at the top; `do {} while(--copy)` keeps an `inc` per point; only a pointer
(`pPoint = &pOut[n]; n += count; do {...; ++pPoint;} while (--copy)`) gives the original's diagonal loop shape, but then the
compiler hoists the pointer above the range check and the fail block differs (see best.cpp). Direction: `nStep > 0 ? 2 : 0`
and `? 1 : 3` match. X-major branch (`nAbsDiffX >= nAbsDiffY`) comes before the y-major one.
