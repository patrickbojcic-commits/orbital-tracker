# Geodetic → Az/El Reference Sheet

The full pipeline from "ground station lat/lon/alt + satellite ECEF position"
to "azimuth/elevation as seen by the observer." This is the math `perturb`
does NOT provide — it's the original piece of this project.

---

## Step 1 — Ground station: lat/lon/alt → ECEF {x,y,z}

Spherical-Earth approximation (good enough before adding ellipsoid correction):

```
r = R_earth + alt

x = r * cos(lat) * cos(lon)
y = r * cos(lat) * sin(lon)
z = r * sin(lat)
```

- `lat`, `lon` must be in **radians** (convert from degrees: `rad = deg * π/180`)
- `R_earth` ≈ 6371 km (mean radius, spherical approx)
- Convert once at construction (ground station rarely changes); store both
  degrees (for display/config) and radians (for math) if useful

This gives `R_station = {x, y, z}`, in **ECEF** (Earth-Centered, Earth-Fixed) —
same origin and axis convention as the satellite position below.

---

## Step 2 — Satellite position: from `perturb`

`perturb::Satellite::propagate(...)` (or equivalent) returns a `StateVector`
with `.position` already in Cartesian {x,y,z} (TEME frame) relative to
Earth's center — call this `R_sat`.

> Note: TEME vs ECEF is a subtlety to be aware of (TEME is inertial /
> doesn't rotate with Earth, ECEF does) — flagged here, not solved yet.
> Worth confirming exactly which frame `perturb` outputs before assuming
> they're directly comparable.

---

## Step 3 — Range vector (station → satellite)

```
R_range = R_sat - R_station
```

Vector with tail at the ground station, tip at the satellite. Still
expressed in ECEF axes — not yet in terms the observer can use directly.

---

## Step 4 — Local ENU frame at the station

Three mutually perpendicular unit vectors, anchored at the station:

```
û (Up)    = R_station / |R_station|                  (zenith direction)
ê (East)  = normalize( ẑ × û )      where ẑ = {0,0,1} (Earth's polar axis)
n̂ (North) = normalize( û × ê )
```

**Order matters for cross products** — verify with a concrete test case
(e.g., standing on equator at lon=0°) rather than guessing, since swapping
operand order flips the sign.

---

## Step 5 — Project range vector onto ENU frame

```
Up_component    = R_range · û
East_component  = R_range · ê
North_component = R_range · n̂
```

(`·` = dot product — "how much of R_range points along this direction")

---

## Step 6 — Elevation

```
horizontal_distance = sqrt(East_component² + North_component²)
Elevation = atan2(Up_component, horizontal_distance)
```

Use `atan2`, not `atan(up/hor)` — avoids divide-by-zero when satellite is
directly overhead, and `atan2` doesn't need a separate quadrant check.

---

## Step 7 — Azimuth

```
Azimuth = atan2(East_component, North_component)
```

- Note the argument order: `atan2(East, North)`, not `atan2(North, East)` —
  verified against due-East (should = 90°) and due-North (should = 0°) test cases.
- Result range is **−180° to +180°**. Azimuth convention is **0°–360°**, so:
  ```
  if Azimuth < 0: Azimuth += 360
  ```

---

## Quick mental picture

```
        sat
         /|
        / |
       /  | up
      /   |
     /θ___|
    S  hor   P
```

- `S` = station, `P` = shadow point directly below satellite (right angle here)
- `θ` at S = elevation angle, between horizontal leg and line-of-sight (hypotenuse)
- ENU axes (û, ê, n̂) are all anchored at S, not at P or at Earth's center

---

## Known open questions / things to double check later

- [ ] Confirm whether `perturb`'s `StateVector.position` is TEME or ECEF —
      if TEME, need a rotation (by Greenwich Sidereal Time) before this
      pipeline is valid, since TEME doesn't rotate with Earth and ECEF does
- [ ] Spherical Earth approximation used in Step 1 — revisit with WGS84
      ellipsoid correction for higher precision later
- [ ] Validate final az/el output against Heavens-Above for ISS at a known time/location
