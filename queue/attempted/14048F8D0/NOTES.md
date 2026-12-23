
## 2r-ai7z (claude), 2026-12-23 22:00:06Z

# 0x14048F8D0: AI of a monster that patrols (no 1.14d counterpart found)
Whole AI; equal up to the first of the three walks. It strikes in combat, runs at a target nearer than aip3, else walks to a point left of itself, then to one of two points, then the other.
Left: the original adds nX to `roll % 20` first and takes 40 (or 10) away last. Ours folds the constant into the `% 20` (plain `%`), or stores the seed between the two rolls
(`SEED_RollLimitedRandomNumber`, this candidate, which has the arithmetic right).
Tried: unsigned and int limited rolls, ranges (-40..-20, -10..10), the range or offsets as locals or helper arguments, four seed roll bodies.
