# 0x141119670

Swaps two tasks {optional<u64>, callable (0x14008F8C0 moves, 0x14005F1C0 resets), id}: move-constructs a temporary, move-assigns right into left (0x141113170), then assigns the temporary into right. Matches.

The optional assignment shape (also in 0x140C1A430 and 0x14087D040): read the value into a local `T v` when the other is engaged, then `if (other && this) assign; else if (other) construct; else if (this) clear`. The uninitialized local is the original's stray stack read.
