# Engineering Agent Standard v1.0

## Scope and change control
- These instructions apply throughout this repository; read any more-specific AGENTS.md before editing its subtree. Follow explicit owner authorization and higher-priority instructions.
- Read README, relevant engineering docs, existing tests and CI before changing code. Identify the base commit, affected files, assumptions and risks; make the smallest justified change.
- Work only on an explicitly approved development branch. Never change the default or production branch, merge, enable auto-merge, release, deploy, publish, change access, connect services, or edit another repository without separate explicit owner approval.
- Before creating a branch, pushing or opening a PR, inspect workflow triggers, deployment configuration and known hosting integrations. If a connected host's branch/preview policy is unknown or an unintended deployment is possible, stop and report the blocker; do not alter deployment settings.
- Never commit credentials, private data, local configuration, or generated secrets. Use synthetic fixtures and least privilege. Do not run unreviewed scripts or weaken security or tests to obtain a passing result.
- Preserve existing licenses, attribution, documented limitations, and verified historical results. Do not invent performance measurements, hardware validation, academic credentials, or test outcomes.

## Quality gate
- Validate equations, units, assumptions, ranges, boundary conditions and numerical tolerances wherever applicable. Add focused regression tests for changed behavior; preserve backward compatibility unless approved.
- Run the relevant commands below and the repository's CI-equivalent checks. Distinguish passed, failed, skipped and not run; record actual commands and environment. Never claim success from inspection alone.
- Inspect the final diff for scope, secrets, unintended generated files, documentation accuracy and deployment risk. Use a draft PR for owner review, with base/head SHA, summary, validation evidence, known limitations and rollback instructions. Do not merge it.
- Do not treat this file as a security enforcement mechanism: branch rules, CI and deployment controls remain independent.

## Robot-specific guidance
- Educational Arduino Uno five-channel IR line follower. Read docs/SYSTEM_ARCHITECTURE.md, docs/HARDWARE_SPECIFICATIONS.md, docs/CONTROL_LOGIC.md and docs/BENCH_VALIDATION.md.
- Maintain pin mapping, motor direction, PWM bounds, sensor polarity and fail-safe behavior. Validate line loss, ambiguous sensor patterns, turns, saturation, integral windup and timing. Keep experimental PID disabled by default unless explicitly authorized and physically validated.
- Host tests: `g++ -std=c++11 -Wall -Wextra -Werror tests/control_logic_test.cpp -o /tmp/robot-test && /tmp/robot-test`; `g++ -std=c++11 -Wall -Wextra -Werror tests/line_pid_test.cpp -o /tmp/pid-test && /tmp/pid-test`.
- Arduino Uno compile: follow .github/workflows/robot-checks.yml (arduino:avr core, stage sketch and headers in correctly named directory, compile with arduino:avr:uno).
- Never flash hardware or energize motors without owner approval and bench safety checks. Disconnect motor power for wiring checks; lift wheels for initial trials. Distinguish simulated/compiled logic from physical test evidence; do not present historical footage as verification of new firmware.
