# State-Machine Module Specification

## Module identity

- **Module name:**
- **Directory name:**
- **Header file:**
- **Implementation file:**
- **Optional README:**

## Purpose

- **Problem solved:**
- **Who uses it:**
- **What is explicitly out of scope:**

## States

| State | Meaning | Entry action | Exit action |
|---|---|---|---|
| | | | |

## Events

| Event | Source | Payload | Validity notes |
|---|---|---|---|
| | | | |

## Transitions

| Source state | Event | Guard | Action | Callback | Destination state |
|---|---|---|---|---|---|
| | | | | | |

> Every approved state/event pair must have either a transition row or an explicit **ignored** note.

## Hardware boundary

- **Hardware operations required from application:**
- **Callback or low-level function names:**
- **What this module must not do directly:**

## Callbacks

| Callback | Trigger condition | Parameters | Can be `NULL`? |
|---|---|---|---|
| | | | |

## Timing

- **Ticker function name:**
- **Ticker call interval ownership (application-side):**
- **Tick-based parameters and defaults:**
- **Any millisecond conversion note tied to ticker interval:**

## Public API

| Function | Signature | Behavior summary | Error/null behavior |
|---|---|---|---|
| | | | |

## Constraints

- **Storage model (static/global/stack):**
- **Heap usage policy:**
- **RTOS dependency policy:**
- **C/C++ compatibility requirements:**

## Verification cases

| Case | Setup | Stimulus | Expected result |
|---|---|---|---|
| | | | |

## Approval checkpoint

- **Approved:** no
- **Approved by:**
- **Date:**
- **Notes and changes requested:**
