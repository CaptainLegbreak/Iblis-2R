# 0x14136C180

Locale reply handler: clears the client's busy flag, passes a failure status straight to the listener (tail call), else reads "selected_locale" and "selected_asset_locale" from the JSON reply (old jsoncpp Value: operator[] 0x1415374F0, copy 0x141536730, dtor 0x1415369E0) and hands both strings on, or reports status (9, 10). Matches; the status is an 8-byte union read before the store, and the JSON part sits in a forced-inline helper so the failure path can tail-call.
