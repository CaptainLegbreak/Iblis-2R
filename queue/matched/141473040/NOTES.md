# 0x141473040

Telemetry flow control: parses new rules from JSON (0x141481C00, with the version at +0x58); on success adds them to the table at +0x60 under the SRW lock at +0x88 (Table::Add 0x141472510, as in 0x141473160) and returns true; on failure, when the log level is set and at most 4, logs "FlowControl: Failed to parse rules: %s" with the JSON text (0x141480DB0) under "Telemetry", and returns false. The parsed rules are destroyed through 0x141472430.
