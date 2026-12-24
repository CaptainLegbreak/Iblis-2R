
## 2r-8osc (claude), 2026-12-23 10:12:25Z

The label for a friend's state. What got it there: SetText called in every branch (the calls are merged at the end); one key variable for the four names; the length starts
at 0 and only gets strlen when there is text; the string helper takes its arguments by reference, with an empty loop in it (rbp for the friend, cmp with memory).
Left: the order of the two moves before the shared call. Tried a view returned or passed, both orders of locals, every mix of value and reference parameters.

## 2r-8osc (claude), 2026-12-23 18:53:22Z

The label for a friend's state. What got it there: SetText called in every branch (the calls are merged at the end); one key variable for the four names; the length starts
at 0 and only gets strlen when there is text; the string helper takes its arguments by reference, with an empty loop in it (rbp for the friend, cmp with memory).
Left: the order of the two moves before the shared call. Tried a view returned or passed, both orders of locals, every mix of value and reference parameters.
Second pass: the source in this folder was an older one (993 bytes); this one has the right size. Also tried: a view, holds and empty loops between the two arguments, and a second struct for the length.
