
## 2r-c104 (claude), 2026-12-20 01:36:10

# 0x1400C7420 (three seed rolls from the player unit into four globals)

Semantics are certain: player = sub_140073B10(g_PlayerIndex); with a player, three inlined
SEED_RollLimitedRandomNumber calls on its seed (+0x28): 375, 1500, 71 (in that order), giving
g_2314 = a + 125, g_237C = b + 500, g_2310 = g_2378 = c + 92; without one, 127, 127, 312, 1250.
The original never reloads the seed between rolls and stores it once (after the third step), so every global store
comes after the rolls.

Left: layout. The original keeps the two branches apart (each with its own stores and epilogue: then-branch stores
237C, 2310, 2378, 2314; else-branch 2310, 2378, 2314, 237C) and uses only rbx (unit) plus volatile registers
(a in r11). Storing all four in the same order in both branches makes MSVC merge the stores into one tail;
`g_2378 = g_2310` keeps the branches apart but the then-branch still schedules differently (ours saves rbx as well
as rdi). Storing a global between rolls makes MSVC reload the seed (aliasing), so the rolls must come first.
Tried store orders (c,c,a,b / b,c,c,a / a,b,c,c), globals assigned straight from the rolls, the 2378 copy in one
or both branches.
