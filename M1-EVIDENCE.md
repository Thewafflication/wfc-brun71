# wfc-brun71: M1 evidence inventory

**Status:** In progress; source and documentation review, 2026-12-03.

## Scope and evidence

The [compatibility record](COMPATIBILITY.md) documents the behavior and
states that no rule has been compared with BRUN71 under DOS. The requirement
and test inventory below covers text-mode core and WFC integration. Graphics
screens and the PDS UI Toolbox are separate proposed expansions; approval of
their scope and acceptance criteria remains open. REQ-0009 records the
interpreted key-trap scope; use its detailed limits when planning native and
procedure-level support.

## Requirement inventory

This list identifies existing records, not a claim of reference parity.
Test IDs are those named in each record; consult its verification section
for scope and the test index for actual execution paths.

| Requirement | Subject | Test IDs named in record |
| --- | --- | --- |
| [REQ-0001](requirements/req-0001-text-screen.md) | Text screen of `SCREEN 0` | TC-0001 |
| [REQ-0002](requirements/req-0002-keyboard.md) | Keyboard and `INKEY$` | TC-0002 |
| [REQ-0003](requirements/req-0003-console-host.md) | Code page 437 and the Windows console host | TC-0003, TC-0004 |
| [REQ-0004](requirements/req-0004-pds-programs.md) | PDS programs run in WFC | TC-0005 |
| [REQ-0005](requirements/req-0005-input.md) | `INPUT`, `LINE INPUT` and `INPUT$` | TC-0005, TC-0006 |
| [REQ-0006](requirements/req-0006-print-using.md) | `PRINT USING` | TC-0005, TC-0007 |
| [REQ-0007](requirements/req-0007-sound.md) | `SOUND`, `PLAY`, `BEEP` and `SLEEP` | TC-0005, TC-0008 |
| [REQ-0008](requirements/req-0008-soft-keys.md) | Soft keys: `KEY n`, `KEY ON`, `KEY OFF`, `KEY LIST` | TC-0005, TC-0009 |
| [REQ-0009](requirements/req-0009-key-traps.md) | Key trapping: `ON KEY(n) GOSUB`, `KEY(n) ON/OFF/STOP` | TC-0005, TC-0010 |
| [REQ-0010](requirements/req-0010-errors-write-screen.md) | Run-time error messages, `WRITE` and `SCREEN()` | TC-0001, TC-0005, TC-0011 |
| [REQ-0011](requirements/req-0011-text-forms.md) | VB6 forms in text mode | TC-0005, TC-0012, TC-0013 |

## Remaining M1 work

Complete the member-level and behavior-level matrix, identify reference
fixtures and environment details, and resolve scope decisions in the
[completion plan](COMPLETION-PLAN.md). A test ID in this inventory identifies
an existing test; it does not imply that all associated behavior is verified.
