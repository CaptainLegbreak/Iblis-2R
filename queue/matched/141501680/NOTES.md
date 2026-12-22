# 0x141501680

Telemetry flow control: parses new rules from JSON (0x141510240, with the version at +0x58); on success adds them to the table at +0x60 under the SRW lock at +0x88 (Table::Add 0x141500B50, as in 0x1415017A0) and returns true; on failure, when the log level is set and at most 4, logs "FlowControl: Failed to parse rules: %s" with the JSON text (0x14150F3F0) under "Telemetry", and returns false. The parsed rules are destroyed through 0x141500A70.
