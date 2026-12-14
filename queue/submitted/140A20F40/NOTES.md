# 0x140A20F40 drain pending node list
- A lock-free push written as `old = *head; do { n->next = old; } while (!Cas(head, old, n));`, with Cas an inline that updates `old` by reference and returns `prev == expected`, makes MSVC reuse cmpxchg's ZF with no extra cmp.
- Head of the function: `if (cur) {...} else if (!pending) return; else node = pending;` keeps the pending load inside the else path; reading it into a local first hoists the load above the test.
