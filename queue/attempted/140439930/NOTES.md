
## 2r-l35k (claude), 2026-12-24 03:50:52Z

Equal but for the order of the assert blocks after the return: the original has the unit-type assert of the difficulty loop first, then the
null assert; ours has null first and the type assert last. Same difference in every open quest function that loops over the three difficulties
(140409C70, 140422DB0, 140424C80, 140435C50, 140438220, 14043B770, 14038AF60, 14040B320, 14043D3E0, ...).

What the order says: cl places the exits of a loop as "exit of the loop's first block, then the others from last to first". The original's order
fits a loop whose first block is the type test, with the null test at its end (and once before it). A source written that way (null assert before the loop and
again in the loop's step) gives type, null, null, flags: the original's order, but with the null test and its assert twice in the code. 80 forms of the
loop, the asserts, the getters and the assert macro were tried; all others keep null first. So it looks like the profile build's layout, not source.
