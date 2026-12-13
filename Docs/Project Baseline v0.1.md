# AIM TRAINER
# PROJECT BASELINE v0.1

**Document Type:** Project Baseline  
**Status:** Approved Planning Baseline  
**Engine:** Unreal Engine 5.9 Release  
**Primary Platform:** Windows 10 / Windows 11  
**Primary Language:** C++  
**UI Technology:** UMG  
**Last Updated:** 2026-12-12

---

## 1. Project Overview

Aim Trainer is a standalone 3D aim-training application for Windows.

The application is intended to provide controlled mouse-aim training scenarios, reliable input processing, session evaluation, statistics, and local persistence.

The application must operate independently after installation. An internet connection, Epic Games Launcher, and Unreal Editor must not be required for normal runtime operation.

### 1.1 Product Objectives

- Provide a reliable and responsive aim-training environment.
- Prioritize accurate and predictable mouse input.
- Establish a stable application core before implementing training modes.
- Support measurable training sessions and results.
- Store user data locally.
- Maintain a modular architecture that supports future expansion.
- Deliver a standalone Windows application.

### 1.2 Target Platform

- Windows 10.
- Windows 11.
- 64-bit application.
- Unreal Engine 5.9 Release.
- Desktop mouse and keyboard input.

Windows compatibility must be verified through actual packaged builds. Compatibility must not be inferred solely from successful compilation.

---

## 2. Technology Baseline

| Area | Decision |
|---|---|
| Engine | Unreal Engine 5.9 Release |
| Primary language | C++ |
| Secondary implementation technology | Blueprints |
| UI | UMG |
| Platform | Windows 10 / 11 x64 |
| Persistence | USaveGame only |
| Profile model | Single profile |
| Runtime connectivity | Fully offline |
| Initial distribution target | Portable ZIP |

C++ is the primary implementation technology. Blueprints may be used where they provide a clear practical advantage, particularly for presentation and configuration.

The project must avoid unnecessary architectural complexity.

---

## 3. Development Philosophy

Development must follow a core-first approach.

The application core must be implemented and validated before training modes are introduced.

A successful compilation alone does not establish that the core is complete.

The core must satisfy its functional acceptance criteria and pass the relevant verification procedures.

### 3.1 Development Sequence

1. Core foundation.
2. Core integration and validation.
3. First training mode.
4. Remaining training modes.
5. Extended statistics and additional functionality.
6. Release preparation.

Training modes must not be implemented in parallel with an unfinished core foundation unless a specific dependency-free task is explicitly approved.

---

## 4. MVP Definition

### 4.1 MVP Scope

The first MVP milestone is the operational application core.

It is not necessary for the first MVP to contain all planned training modes.

The core must provide the technical foundation required to add training modes safely and consistently.

### 4.2 Core Acceptance Requirements

The core is considered operational only when all applicable requirements below are satisfied:

1. The application starts correctly.
2. The application shuts down correctly.
3. Core systems initialize in a predictable order.
4. The main UI loads and remains responsive.
5. The input system receives and processes input predictably.
6. Core systems communicate through defined interfaces.
7. Application settings can be saved.
8. Saved settings can be restored after restarting the application.
9. Application state is handled consistently.
10. No reproducible critical crashes remain.
11. No reproducible save-data corruption remains.
12. Relevant automated tests pass.
13. No unexplained critical runtime errors remain.

A feature is not considered verified merely because its implementation is reported as complete.

### 4.3 MVP Exclusions

The following are not prerequisites for the initial core MVP:

- All five training modes.
- Advanced statistics dashboards.
- Multiple user profiles.
- Cloud synchronization.
- Online accounts.
- Multiplayer.
- Online services.
- SQL database integration.

---

## 5. Core Systems

The following systems form the intended application foundation.

### 5.1 Application Lifecycle

Responsibilities:

- Application startup.
- Core-system initialization.
- Application state management.
- Controlled shutdown.
- Runtime error handling.

Initialization and shutdown must be predictable and must not depend on accidental object creation order.

### 5.2 Input System

Responsibilities:

- Mouse input processing.
- Keyboard input processing where required.
- Input configuration.
- Sensitivity configuration.
- Input behavior consistency.

Mouse input accuracy and responsiveness are high-priority technical requirements.

The implementation must distinguish between input event processing and actual physical end-to-end input latency.

### 5.3 Settings System

Responsibilities:

- Store application settings.
- Load settings during startup.
- Apply settings consistently.
- Handle missing or invalid settings.
- Preserve settings across application restarts.

### 5.4 UI System

Responsibilities:

- Main menu.
- Navigation foundation.
- Settings interface.
- Application-state presentation.
- Consistent UI interaction.

The initial UI may be minimal, but it must be functional and extensible.

### 5.5 Core Communication

Core systems must communicate through explicit and maintainable interfaces.

Avoid unnecessary direct dependencies between unrelated systems.

The architecture should support adding training modes without requiring major modifications to the application foundation.

---

## 6. Persistence and User Data

### 6.1 Storage Decision

**USaveGame is the only persistence technology approved for the first version.**

SQLite and other database systems are excluded from the initial architecture.

Do not introduce multiple persistence technologies for the same application data.

### 6.2 Data Scope

The persistence architecture must be capable of storing:

- Application settings.
- Mouse configuration.
- Training configurations.
- Session results.
- Training history.
- Statistics.
- Profile data.

Not every data category needs to be fully implemented during the first core milestone.

### 6.3 Profile Model

The first version supports exactly one user profile.

Do not implement multi-profile management in the initial version.

The data model should avoid unnecessary assumptions that would make future expansion impossible.

### 6.4 Persistence Requirements

The implementation must account for:

- Save-data versioning.
- Missing save files.
- Invalid or corrupted save data.
- Safe loading and saving.
- Default values.
- Error reporting.
- Data integrity.
- Appropriate asynchronous operations where necessary.

The exact save-file structure and storage location must be documented and reviewed.

### 6.5 User Data Location

The proposed Windows user-data location is:

`%LOCALAPPDATA%/AimTrainer/`

This is the planning target for user-generated data.

The exact directory structure must be confirmed during implementation.

User data must not depend on write access to the installation directory.

---

## 7. Training Modes

The planned training modes are:

1. Static Target.
2. Flick Training.
3. Tracking Training.
4. Target Switching.
5. Reaction Training.

These modes are part of the product scope, but they are not required to complete the initial core MVP.

### 7.1 Implementation Order

The first training mode must be selected and implemented only after the core foundation has passed its validation milestone.

The remaining modes should follow a shared, reusable gameplay architecture.

Each mode must have independently defined requirements, scoring rules, configuration, and acceptance criteria.

---

## 8. Performance Requirements

Performance is a major product requirement because the application is intended for precise mouse training.

The architecture and implementation should prioritize:

- Consistent frame pacing.
- Low input-processing overhead.
- Predictable input handling.
- Stable long-session operation.
- Minimal unnecessary runtime allocations.
- Avoidance of avoidable frame-time spikes.

### 8.1 Preliminary Performance Targets

The following values are provisional targets, not approved universal hardware requirements:

| Metric | Preliminary Target |
|---|---:|
| Average FPS | >= 240 |
| 1% Low FPS | >= 200 |
| P99 Frame Time | <= 8 ms |

These targets must be evaluated against an explicitly defined hardware baseline.

Do not claim that they are achieved without reproducible measurements and recorded test conditions.

---

## 9. QA and Quality Requirements

Quality assurance must be integrated into development rather than postponed until release.

### 9.1 Testing Levels

- Unit Testing.
- Integration Testing.
- System Testing.
- Performance Testing.
- Stability Testing.
- Acceptance Testing.

### 9.2 Priority Areas

**P0 — Critical**

- Application lifecycle.
- Mouse input.
- Core system communication.
- Persistence integrity.
- Critical stability.

**P1 — High**

- Performance.
- UI functionality.
- Training-mode integration.
- Offline operation.

**P2 — Additional**

- Extended statistics.
- Profile expansion.
- Import/export.
- Additional usability features.

### 9.3 Test Evidence

Every verification report must distinguish:

- Passed.
- Failed.
- Blocked.
- Not Tested.

A reported successful build is not sufficient evidence for functional acceptance.

Tests must include relevant environment details, such as:

- Application version and commit.
- Windows version.
- CPU and GPU.
- RAM.
- Resolution and refresh rate.
- Mouse DPI and polling rate where relevant.
- FPS and VSync configuration.
- Build configuration.

Physical end-to-end input latency must not be claimed as verified through ordinary application timers alone.

---

## 10. Offline Operation

Normal application functionality must not require an internet connection.

The following must be available offline:

- Application startup.
- Main menu.
- Settings.
- Training functionality.
- Session results.
- Local statistics.
- Save and load operations.

Offline operation must be verified using a packaged application in an environment where network access is unavailable.

---

## 11. Release Strategy

### 11.1 Initial Distribution

The preliminary initial distribution format is a Portable ZIP archive.

Example naming convention:

`AimTrainer_v1.0.0_Windows_x64.zip`

An installer is not required for the initial release.

### 11.2 Build Configurations

Development, testing, and release builds must be treated as separate purposes.

The Shipping build must not require Unreal Editor or Epic Games Launcher.

### 11.3 Release Requirements

Before release:

- Build and packaging must complete successfully.
- Runtime dependencies must be identified and verified.
- The packaged application must run independently.
- Windows compatibility must be tested.
- Offline operation must be verified.
- Save/load behavior must be tested.
- Stability and performance must be evaluated.
- Release documentation must be prepared.
- The ZIP archive must pass integrity verification.

The actual packaged directory structure must be based on the output of Unreal packaging, not an assumed folder layout.

---

## 12. Development Workflow and Repository Rules

### 12.1 Exclusive Implementation Responsibility

All implementation work is performed exclusively by Kimi K3.1 Pro through OpenCode.

ChatGPT is responsible for:

- Requirements engineering.
- Architecture planning.
- Technical research.
- Game design.
- Task preparation.
- Implementation report review.
- QA planning.
- Project management.

ChatGPT must not act as a parallel implementation agent.

### 12.2 Repository Source of Truth

The Git repository is the authoritative source for implementation status.

Project documentation and planning discussions do not prove that a feature has been implemented.

Any discrepancy between documentation and repository implementation must be identified explicitly.

### 12.3 Repository Safety

Before implementation, the agent must inspect:

- Repository structure.
- Git status.
- Existing source files.
- Project configuration.
- Dependencies.
- Existing documentation.
- Uncommitted changes.

Destructive operations, publishing, pushing, merging, and other externally visible Git operations require explicit authorization.

The current GitHub repository is initially empty. Its actual contents must be inspected before implementation begins.

### 12.4 Implementation Reports

Every implementation task must produce a report containing:

- Objective and scope.
- Requirements completed.
- Files created or modified.
- Important architectural decisions.
- Build results.
- Test results and evidence.
- Known issues.
- Unverified requirements.
- Git status and relevant change summary.
- Regression risks.
- Recommended next actions.

Claims must be distinguished from verified results.

---

## 13. Milestones

### M0 — Project Preparation

- Confirm local development environment.
- Inspect repository.
- Verify Unreal Engine and toolchain availability.
- Establish project structure and documentation baseline.

### M1 — Core Foundation

- Create the Unreal project foundation.
- Implement the initial core architecture.
- Establish application lifecycle.
- Establish functional UI foundation.
- Establish input foundation.
- Implement settings persistence using USaveGame.
- Add relevant automated tests.
- Produce an implementation and verification report.

### M2 — Core Validation

- Verify startup and shutdown.
- Verify core-system initialization.
- Verify UI responsiveness.
- Verify input behavior.
- Verify settings persistence across restarts.
- Verify error handling and stability.
- Resolve critical defects.

M1 and M2 together establish the initial core MVP. The core MVP must not be declared complete until its acceptance criteria are verified.

### M3 — First Training Mode

- Select the first training mode.
- Define its detailed requirements.
- Implement the mode using the validated core.
- Verify gameplay, scoring, and session results.

### M4 — Remaining Training Modes

- Implement the remaining planned modes.
- Reuse shared gameplay and scoring systems.
- Perform integration and regression testing.

### M5 — Statistics and Extended Functionality

- Extend training history.
- Add statistics presentation.
- Improve configuration and user experience.
- Evaluate additional features.

### M6 — Release Preparation

- Finalize Shipping configuration.
- Package the application.
- Verify Windows compatibility.
- Verify offline operation.
- Complete release QA.
- Prepare the Portable ZIP distribution.

---

## 14. Open Technical Decisions

The following details require further technical investigation or explicit approval:

- Exact module and subsystem boundaries.
- Final input-processing implementation.
- Exact save-game class and data schema.
- Save-data migration strategy.
- Exact user-data directory structure.
- First training mode selection.
- Final UI visual design.
- Hardware baseline for performance targets.
- Exact Windows test configurations.
- Release update policy.
- Runtime dependency requirements.

These open details do not invalidate the approved decisions in this baseline.

---

## 15. Baseline Governance

This document records the approved planning decisions for Aim Trainer v0.1.

Changes to the following require explicit project-level review:

- Technology stack.
- MVP definition.
- Persistence technology.
- Profile model.
- Development sequence.
- Offline requirement.
- Target platforms.

Technical implementation details may be refined as research and implementation evidence become available.

A change to an approved decision must be documented rather than silently introduced.

---

**END OF PROJECT BASELINE v0.1**