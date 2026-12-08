# wfc-brun71: compatibility completion plan

**Status:** Proposed; baseline 2026-12-03. **Version:** 0.7.1.

**Reference target:** BRUN71.EXE 7.1.

## Baseline and scope

Text screen, input, keyboard, printing, sound and WFC text-mode forms have
implementations. The compatibility record says no rule has been checked
against BRUN71 under DOS. Graphics and the PDS UI Toolbox are later scope;
this track is outside WFC VB6 1.0.

This plan defines proposed work, not a claim that compatibility has been
measured. Scope changes and variances require the relevant owner decision.
The library version and release schedule are not changed by this plan.

## Milestones and increments

Complete increments in order within a milestone; milestones may overlap when
their dependencies and files permit. Each increment produces a reviewable
change with requirements, tests and evidence updated together.

### M1: Scope and baseline

- [x] **M1.1** Separate text-mode completion from graphics and the PDS UI
  Toolbox.
- [x] **M1.2** Inventory implemented rules, requirements, tests and host
  differences in the [compatibility record](COMPATIBILITY.md) and the
  [M1 evidence inventory](M1-EVIDENCE.md).
- [ ] **M1.3** Record an owner decision for each expansion and its acceptance
  boundary.

**Progress:** See the [M1 evidence inventory](M1-EVIDENCE.md). The remaining
unchecked work and scope decisions are open.

**Exit:** All increments have linked evidence or an explicitly approved
variance; the milestone status and remaining work are recorded.

### M2: DOS reference probes

- [ ] **M2.1** Establish a reproducible DOS reference environment and capture
  its identity.
- [ ] **M2.2** Probe screen, input, keyboard, print, sound, errors and control
  flow.
- [ ] **M2.3** Map observed results and differences to stable requirements and
  regression cases.

**Exit:** All increments have linked evidence or an explicitly approved
variance; the milestone status and remaining work are recorded.

### M3: Text-mode completion

- [ ] **M3.1** Validate cursor, insert and delete behavior against DOS.
  The documented editing keys are implemented and checked by TC-0006.
  Initial mode, tab and word boundaries, and clipped input need a probe.
- [ ] **M3.2** Close native and interpreter key-trap and procedure-level
  checks.
- [ ] **M3.3** Address background PLAY and confirmed error and default-type
  differences.

**Exit:** All increments have linked evidence or an explicitly approved
variance; the milestone status and remaining work are recorded.

### M4: Optional expansion

- [ ] **M4.1** If approved, specify graphics screens with representative PDS
  program fixtures.
- [ ] **M4.2** If approved, specify the UI Toolbox in separate increments and
  validate behavior.
- [ ] **M4.3** Otherwise record graphics and toolbox as deferred without
  blocking text-mode completion.

**Exit:** All increments have linked evidence or an explicitly approved
variance; the milestone status and remaining work are recorded.

### M5: Release readiness

- [ ] **M5.1** Validate standalone and WFC integration with representative
  programs.
- [ ] **M5.2** Collect x64 local and x86/ARM64 CI results and reconcile
  compatibility records.
- [ ] **M5.3** Publish requirement traceability, reference evidence and
  approved variances.

**Exit:** All increments have linked evidence or an explicitly approved
variance; the milestone status and remaining work are recorded.

## Verification and completion gate

- Every in-scope requirement has a status and linked test or reference
  evidence; unknowns and unsupported behavior are not counted as passing.
- Record reference component, environment, expected and actual behavior,
  and a disposition for each difference. Update compatibility documentation
  in the same increment as behavior or evidence changes.
- Run the library commit gate and x64 verification locally; use CI for x86
  and ARM64. Validate standalone and WFC integration when each is claimed.
- Record approved exclusions, platform results, package verification and
  release readiness before declaring the agreed scope complete.

## Dependencies and decisions

Reference systems, test fixtures, provider availability and any foreign
client or host support must be identified before their corresponding
increments can close. Existing approved WFC deferrals remain in force.
Library changes that require WFC integration are coordinated separately;
this plan does not authorize changes to the parent WFC repository.
