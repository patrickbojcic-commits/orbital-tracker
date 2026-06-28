# Orbital Tracker — Project Log

## Purpose & Goal
Resume-level project for flight software / embedded systems internships
(target companies: Varda, Turion, similar). Goal: build a general-purpose
satellite tracker — works for *any* TLE-defined object — that:
1. Propagates orbital position from a TLE
2. Computes azimuth/elevation look angles from a ground location
3. Drives a real two-axis physical mount to point at the object

ISS is the **validation target** (not the whole point of the project) —
chosen because it's naked-eye visible with frequent, predictable passes,
so pointing accuracy can be confirmed physically (watch the sky + watch
the mount agree), not just trusted on faith in the math.

## Team Split
- **Pat (me):** owns all software — propagation, ground station logic,
  serial protocol, MCU firmware
- **Friend (mechanical engineer, automotive-focused):** owns the physical
  two-axis mount — frame, bearings/pivots, motor mounting, structural
  rigidity against wind load

## Key Architectural Decisions
- **Language: C/C++ for the entire core system** — propagator, ground
  station logic, serial communication, AND MCU firmware. One language,
  full stack. Python is optional and *only* for non-critical side tools
  (e.g. a validation plot or dashboard) — never part of the core logic.
- **SGP4 implementation: using [`perturb`](https://github.com/gunvirranu/perturb)
  by gunvirranu** — chosen deliberately over (a) a black-box pip-style
  library and (b) writing SGP4 from scratch. Rationale: SGP4 has enough
  subtle edge cases that re-deriving it from the spec risks an unfinished
  or silently-wrong propagator; `perturb` wraps the real Vallado reference
  math (kept in its `original/` folder) in a modern, readable, MIT-licensed
  C++11 interface, and is explicitly embedded-friendly (no dynamic memory,
  no exceptions) — useful later for MCU-side work. Plan: read the wrapper
  *and* the original Vallado source underneath, not just call it blindly.
- **Integration method: git submodule** at `external/perturb`, compiled
  alongside project code via a hand-written Makefile (not CMake, to keep
  build-system learning in scope).
- **Dev platform: Mac (macOS/Unix)** for now. Termios, POSIX APIs, a real
  Makefile, and the terminal/git workflow are all in scope as deliberate
  learning, since macOS is Unix and most of this transfers. True
  Linux-specific pieces (systemd, journald, epoll) are explicitly
  deferred — not needed until there's a real deployed Linux box.
- **Linux box (Raspberry Pi or similar): deferred until hardware arrives.**
  At that point the Mac becomes the dev machine and the Pi becomes the
  actual deployed ground station — mirrors a real dev-machine /
  deployed-target split, not a compromise.
- **Ground location is config/input, not hardcoded** — lat/lon/alt is
  passed into the look-angle function as a parameter, so the tracker
  isn't tied to one physical location.
- **TLE freshness:** static local TLE file for now (to isolate and validate
  the math first); daily automated TLE re-fetch from CelesTrak is a
  planned later feature, deliberately deferred until propagation is
  proven correct.

## Working Agreement w/ Claude
- Pat wants to be the primary source of questions and do the actual
  conceptual/design thinking himself — Claude acts as a **Socratic
  partner/reviewer**, not an author, for anything in the "hard logic"
  category (orbital mechanics, propagator integration, protocol design,
  control logic).
- **Exception: terminal/git/tooling commands** — Claude gives direct,
  concrete commands for this category since it's plumbing, not the
  learning target. Terminal fluency is expected to accumulate naturally
  through repetition, not deliberate study.
- Claude should periodically check understanding rather than assume it,
  and should resist over-explaining or dumping unrequested multi-step
  plans — let Pat steer pacing and depth.

## Background / Prior Context
- Pat has prior C++ experience from writing a satellite power management
  state machine at SSRL (real-time, hardware state, voltage thresholds,
  UART, power cycling) — this is **not** a C++ beginner project. The new
  learning surface is orbital mechanics math, serial protocol design vs.
  a *new* protocol, and Linux/Unix systems programming — not C++ syntax.
- Targeting internship applications referencing flight software roles
  (Varda-style "systems beneath abstraction layers," Turion-style FDIR /
  NASA cFS-adjacent language). Project is explicitly meant to map onto
  that language: real-time embedded, serial/UART, systems thinking,
  fault handling.

## Current State (as of this log)
- Project repo created and pushed: `github.com/patrickbojcic-commits/orbital-tracker`
- File structure in place:
  ```
  orbital-tracker/
  ├── README.md
  ├── Makefile
  ├── .gitignore
  ├── data/
  │   └── iss.tle          (not yet populated with real data)
  ├── external/
  │   └── sgp4/             (placeholder dir, superseded by perturb submodule)
  ├── src/
  │   ├── main.cpp
  │   ├── tle_loader.cpp/.h
  │   └── propagator.cpp/.h
  ├── tests/
  └── build/
  ```
- Git identity configured correctly (Patrick Bojcic / patrickbojcic@icloud.com)
- **In progress / blocked:** adding `perturb` as a git submodule at
  `external/perturb` — repeated freezing during `git submodule add`
  (slow network, not corruption). Cleanup steps when retrying:
  ```bash
  rm -rf external/perturb
  rm -rf .git/modules/external/perturb
  cat .gitmodules   # confirm no stale entry; if present: git submodule deinit -f external/perturb
  git submodule add https://github.com/gunvirranu/perturb.git external/perturb
  ```
- **No hardware yet** (~1 month out) — all current work is software-only:
  get TLE loading + SGP4 propagation correct and validated before any
  serial/motor work begins.

## Immediate Next Steps
1. Get `perturb` submodule successfully cloned into `external/perturb`
2. Get a real current ISS TLE into `data/iss.tle` (via CelesTrak query
   URL or `curl`, e.g.
   `curl "https://celestrak.org/NORAD/elements/gp.php?CATNR=25544&FORMAT=tle" -o data/iss.tle`)
3. Build and run `perturb`'s own example program first, to confirm the
   library works standalone before writing any integration code
4. Write a minimal program: load TLE → construct `perturb::Satellite` →
   propagate to a chosen time → print raw TEME position/velocity
5. **Validate that raw output** against an independent trusted source
   (e.g. Heavens-Above) for the same satellite/timestamp, before writing
   any az/el conversion code
6. Only after validation passes: write the coordinate transform from
   Earth-centered TEME position → local azimuth/elevation from a given
   ground location (this is new math, not provided by `perturb`)
