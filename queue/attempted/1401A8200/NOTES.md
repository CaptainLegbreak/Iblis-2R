
## 2r-6yyw (claude), 2026-12-22 11:41:49Z

# 0x1401A8200

Gives the unit skill 184 (adds it if missing), sets level 1, refreshes it, then sets the best copy's +0x10 to 4.
Best candidate (break-form lookup) is 2 bytes short after the dropped assert-message setup: everything matches
except block layout of the first lookup. The original's natural loop exit jumps straight to the add call and the
found path goes through a redundant `test rcx,rcx`; ours lets the exit fall into that test (or, with a return
inside the loop, threads the found path instead). Also the second loop's `xor edx,edx` comes after its null test in
the original. Tried return-in-loop, break, result variable, while-condition and if/else caller forms.
