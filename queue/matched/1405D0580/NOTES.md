Lever: the fourth 32-bit member is a float. With four ints the compiler keeps two induction variables for the copy loop
(source and destination); one float among them gives the original's single biased pointer (every read at [rbx + rcx + k]).
