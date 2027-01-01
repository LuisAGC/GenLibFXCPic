# Root README Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Replace the missing root README with a catalog-first README for embedded C developers.

**Architecture:** Add one repository-level Markdown file. The README will catalog public modules, explain portable integration rules, and link to module-specific documentation without introducing build assumptions.

**Tech Stack:** Markdown, existing C99/C++ guarded embedded C headers.

**Spec:** `docs/superpowers/specs/2026-12-31-root-readme-design.md`

## Global Constraints
- The README must be catalog-first.
- The repository has no build system; do not invent build or compiler instructions.
- The README must identify hardware adaptation through caller-supplied callbacks or externally implemented low-level functions.
- The README must link to paths that exist in the repository.
- The README must not claim that modules have stronger guarantees than their headers indicate.

## Review Focus
- The module table must match every top-level module directory: verify all entries exist and descriptions match public APIs.
- Integration advice must remain platform-neutral: verify no MCU, IDE, or timer assumption is presented as required.
- Relative links must resolve: run a Markdown link check or an equivalent file-existence check.
- Timing language must distinguish configurable ticks from wall-clock milliseconds.
- License attribution must point to the existing `LICENSE` file.

---

### Task 1: Create the root README

**Files:**
- Create: `README.md`
- Reference: `docs/superpowers/specs/2026-12-31-root-readme-design.md`
- Reference: `button/README.md`

**Interfaces:**
- Consumes: public module headers and the existing Apache 2.0 `LICENSE`.
- Produces: a repository-level README with project overview, module catalog, integration guidance, timing conventions, and license section.

- [ ] **Step 1: Draft the project overview**

Create `README.md` with a title and concise description stating that GenLibFXCPic is a collection of reusable embedded C modules for PIC and other bare-metal C projects.

Include a short note that modules expose public headers and are integrated by adding source/header files to the target firmware project.

- [ ] **Step 2: Add the module catalog**

Add a module table with these entries, grouped by purpose:

| Directory | Purpose |
|---|---|
| `millis/` | 32-bit millisecond counter API driven by a periodic timer |
| `button/` | Debounced button state machine with short, long, and release callbacks |
| `led/` | LED on/off/toggle/pulse state machine |
| `clicker/` | Single, double, and triple-click recognition state machine |
| `keypad/` | Matrix/keypad scanning state machine with debounce |
| `at_command_parser/` | Character-by-character AT command parser |
| `i2c_lcd_dma/` | Buffered I2C 4-bit LCD command/string accumulation API |
| `PCD8544/` | PCD8544/Nokia 5110 LCD display driver |

Link `button/README.md` as module-specific documentation. Link module directories, not implementation files that are absent.

- [ ] **Step 3: Add portable integration guidance**

State that callers include the relevant `.h` file and compile the matching `.c` file in their firmware project.

State that hardware-facing modules require platform callbacks or externally defined low-level functions, and that tick timing depends on how often the application calls each module ticker.

Add a no-hardware assumption section:
- No heap allocation is assumed unless a module implementation explicitly uses it.
- No RTOS API is required unless the application supplies callback/timer code.
- No build system is included at repository level.

- [ ] **Step 4: Add a concise usage example**

Add a platform-neutral example showing a periodic 1 ms timer calling `Button_Tick()`, or omit code if a short prose integration description is clearer.

If code is included, use only APIs confirmed by `button/button.h`; do not imply a specific MCU or GPIO library.

- [ ] **Step 5: Add license and repository structure sections**

Add a license section linking `LICENSE` and identifying Apache License 2.0.

Optionally add a short source layout showing that each top-level directory is a module and may contain public headers, implementations, and module-specific docs.

- [ ] **Step 6: Verify README accuracy and links**

Run:

```bash
git --no-pager diff --check
test -f README.md
test -f LICENSE
test -f button/README.md
```

Check every module directory listed in the README exists and that every relative Markdown link resolves to a file or directory.

Expected: no whitespace errors, all referenced paths exist, and no build-system or platform-specific claim appears.

- [ ] **Step 7: Commit the README**

```bash
git add -- README.md
git commit -m "docs: add root README"
```
