# 0x141094E80

Swaps two tasks {optional<u64>, callable (0x14007FF80 moves, 0x14005EF70 resets), id}: move-constructs a temporary, move-assigns right into left (0x14108EDA0), then assigns the temporary into right. Matches.

The optional assignment shape (also in 0x140B9F760 and 0x14080BE30): read the value into a local `T v` when the other is engaged, then `if (other && this) assign; else if (other) construct; else if (this) clear`. The uninitialized local is the original's stray stack read.
