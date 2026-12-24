
## 2r-l22d (claude), 2026-12-24 01:27:40Z

# 0x1404587F0

Distance 161.5. The image copies nSkillId, nSkillLevel, nMissileId and pGame to locals at [rsp+68h], [6Ch], [70h], [88h] at entry instead of using the home slots, as if the body were a second function that takes them by reference. Wrappers, references, a lambda and an argument struct did not do it. noalias on the callees fixes the other stack places.
